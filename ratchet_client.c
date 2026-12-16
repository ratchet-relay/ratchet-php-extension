/* RatchetRelay\Client, and the pool of connections that a PHP process keeps. */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <unistd.h>

#include "php.h"
#include "Zend/zend_enum.h"
#include "Zend/zend_exceptions.h"
#include "Zend/zend_hrtime.h"
#include "Zend/zend_smart_str.h"
#include "php_ratchet.h"

/*
 * A connection that was silent for this long is checked before a request that must not be sent
 * twice. The server closes a silent connection after three keepalive periods of at least 1 s each.
 */
#define RATCHET_IDLE_CHECK_NS (500u * 1000u * 1000u)

/* The question that changes nothing: a list of the topics with this name. Any client may ask. */
#define RATCHET_CHECK_TOPIC "ratchet-php-connection-check"

typedef struct ratchet_client {
	rrc_conn_t *conn; /* NULL when closed, and after a failure until the next request */
	pid_t conn_pid;   /* the process that opened conn */
	zend_hrtime_t last_reply; /* when conn last answered, 0 when not known */
	bool constructed;
	bool closed;
	bool persistent;
	bool skip_pool; /* the next connection is a new one: its node answered BUSY or STOPPING */
	int connect_error; /* the code of the last node that refused a connect, else RRC_SRV_NONE */
	rrc_server_info_t info; /* what the server sent at the last connect */
	zend_string *pool_key;
	ratchet_node_t *nodes;
	uint32_t node_count;
	uint32_t first_node; /* the node of nodes that a connect tries first */
	zend_string *cert_file;
	zend_string *key_file;
	zend_string *ca_file;
	zend_string *server_id;
	uint32_t timeout_ms;
	uint32_t max_redirects;
	zend_object std;
} ratchet_client_t;

static zend_object_handlers client_handlers;

static ratchet_client_t *client_from(zend_object *obj)
{
	return (ratchet_client_t *) ((char *) obj - offsetof(ratchet_client_t, std));
}

/* The pool */

void ratchet_pool_list_free(zval *zv)
{
	ratchet_idle_t *idle = Z_PTR_P(zv);
	pid_t self = getpid();

	while (idle != NULL) {
		ratchet_idle_t *next = idle->next;

		/* A connection of the parent process is the parent's to close. */
		if (idle->pid == self) {
			rrc_close(idle->conn);
		}

		pefree(idle, 1);
		RATCHET_G(pool_count)--;
		idle = next;
	}
}

/* Take an idle connection of this process for the key. NULL when there is none. */
static rrc_conn_t *pool_take(zend_string *key)
{
	zval *zv = zend_hash_find(&RATCHET_G(pool), key);

	if (zv == NULL) {
		return NULL;
	}

	ratchet_idle_t *idle = Z_PTR_P(zv);

	if (idle->pid != getpid()) {
		/* The list is from before a fork: drop it without touching the connections. */
		zend_hash_del(&RATCHET_G(pool), key);
		return NULL;
	}

	rrc_conn_t *conn = idle->conn;

	if (idle->next != NULL) {
		ZVAL_PTR(zv, idle->next);
	} else {
		/* Keep the destructor away from the entry that is handed out. */
		ZVAL_PTR(zv, NULL);
		zend_hash_del(&RATCHET_G(pool), key);
	}

	pefree(idle, 1);
	RATCHET_G(pool_count)--;

	return conn; /* the count of a list dropped above is taken down by its destructor */
}

/* Keep a connection for the next client. False when the pool is full: the caller closes it. */
static bool pool_put(zend_string *key, rrc_conn_t *conn)
{
	zend_long max = RATCHET_G(max_persistent);

	if (max >= 0 && RATCHET_G(pool_count) >= max) {
		return false;
	}

	ratchet_idle_t *idle = pemalloc(sizeof(ratchet_idle_t), 1);
	zval *zv = zend_hash_find(&RATCHET_G(pool), key);

	idle->conn = conn;
	idle->pid = getpid();
	idle->next = NULL;

	if (zv != NULL && ((ratchet_idle_t *) Z_PTR_P(zv))->pid == idle->pid) {
		idle->next = Z_PTR_P(zv);
		ZVAL_PTR(zv, idle);
	} else {
		zval entry;

		ZVAL_PTR(&entry, idle);
		zend_hash_str_update(&RATCHET_G(pool), ZSTR_VAL(key), ZSTR_LEN(key), &entry);
	}

	RATCHET_G(pool_count)++;

	return true;
}

/* The connection */

/* Close a connection that this process opened. One from before a fork is left to the parent. */
static void client_drop(ratchet_client_t *c)
{
	if (c->conn != NULL && c->conn_pid == getpid()) {
		rrc_close(c->conn);
	}

	c->conn = NULL;
}

/*
 * Connect to the first node that answers, from first_node on and round to the ones before it. A
 * node that refuses the hello (STOPPING, NOT_ACCEPTING) is passed over; when every node fails,
 * connect_error keeps the code of the last refusal for throw_connect.
 */
static rrc_status_t client_connect(ratchet_client_t *c)
{
	rrc_status_t rc = RRC_ERR_IO;

	c->connect_error = RRC_SRV_NONE;

	for (uint32_t k = 0; k < c->node_count; k++) {
		uint32_t i = (c->first_node + k) % c->node_count;
		rrc_options_t opts = {0};

		opts.host = ZSTR_VAL(c->nodes[i].host);
		opts.port = c->nodes[i].port;
		opts.cert_file = ZSTR_VAL(c->cert_file);
		opts.key_file = ZSTR_VAL(c->key_file);
		opts.ca_file = ZSTR_VAL(c->ca_file);
		opts.server_id = ZSTR_VAL(c->server_id);
		opts.timeout_ms = c->timeout_ms;
		opts.max_redirects = c->max_redirects;

		int server_error = RRC_SRV_NONE;

		rc = rrc_connect_ex(&opts, &c->conn, &server_error);

		if (rc == RRC_OK) {
			c->conn_pid = getpid();
			c->last_reply = zend_hrtime();
			c->info = *rrc_server_info(c->conn);
			c->skip_pool = false;
			return RRC_OK;
		}

		c->conn = NULL;

		if (rc == RRC_ERR_SERVER) {
			c->connect_error = server_error;
		}

		/* The other nodes would give the same answer. */
		if (rc == RRC_ERR_TLS || rc == RRC_ERR_IDENTITY || rc == RRC_ERR_ARG ||
		    rc == RRC_ERR_NOMEM) {
			break;
		}
	}

	return rc;
}

/* Give the client a connection: an idle one of the pool, else a new one. */
static rrc_status_t client_open(ratchet_client_t *c)
{
	if (c->conn != NULL && c->conn_pid == getpid()) {
		return RRC_OK;
	}

	/* After a fork the connection belongs to the parent. */
	c->conn = NULL;

	/*
	 * An idle connection may be on the node that answered BUSY or STOPPING. The pool does not keep
	 * connections apart by their timeout: each one takes the timeout of the client that takes it.
	 */
	if (c->persistent && !c->skip_pool) {
		while ((c->conn = pool_take(c->pool_key)) != NULL) {
			if (rrc_set_timeout(c->conn, c->timeout_ms) == RRC_OK) {
				c->conn_pid = getpid();
				c->last_reply = 0;
				c->info = *rrc_server_info(c->conn);
				return RRC_OK;
			}

			rrc_close(c->conn);
		}
	}

	return client_connect(c);
}

/* End the use of the connection: back to the pool when it is good, else closed. */
static void client_release(ratchet_client_t *c)
{
	if (c->conn == NULL) {
		return;
	}

	if (c->persistent && c->conn_pid == getpid() && pool_put(c->pool_key, c->conn)) {
		c->conn = NULL;
		return;
	}

	client_drop(c);
}

/*
 * The next request must go to another node. Two answers ask for that: STOPPING, from a node that
 * stops, and BUSY to a request for a topic, from a node that does not have the group of the topic
 * open (it answers that, with no other node to name, until an admin repairs it). Close the
 * connection, and start the next connect at the node after this one in the list (this one comes
 * last), or at the next one when a redirect led here.
 */
static void client_move_on(ratchet_client_t *c)
{
	if (c->conn == NULL) {
		return;
	}

	const char *host = rrc_peer_host(c->conn);
	uint16_t port = rrc_peer_port(c->conn);
	uint32_t next = c->first_node + 1;

	for (uint32_t i = 0; i < c->node_count; i++) {
		if (c->nodes[i].port == port && strcmp(ZSTR_VAL(c->nodes[i].host), host) == 0) {
			next = i + 1;
			break;
		}
	}

	c->first_node = next % c->node_count;
	c->skip_pool = true;
	client_drop(c);
}

/* A status after which the connection cannot be used again. */
static bool status_breaks(rrc_status_t rc)
{
	return rc == RRC_ERR_IO || rc == RRC_ERR_TIMEOUT || rc == RRC_ERR_PROTOCOL ||
	       rc == RRC_ERR_TLS || rc == RRC_ERR_IDENTITY;
}

/* The connect of a client failed: throw for it, with the code of a node that refused the hello. */
static void throw_connect(const ratchet_client_t *c, rrc_status_t rc)
{
	if (rc == RRC_ERR_ARG) {
		zend_throw_exception_ex(ratchet_ce_tls_exception, 0,
		                        "connect: the TLS files or the server identity are not valid");
		return;
	}

	ratchet_throw_status(rc, c->connect_error, NULL, "connect");
}

/* The object */

static zend_object *client_create(zend_class_entry *ce)
{
	ratchet_client_t *c = zend_object_alloc(sizeof(ratchet_client_t), ce);

	zend_object_std_init(&c->std, ce);
	object_properties_init(&c->std, ce);
	c->std.handlers = &client_handlers;

	return &c->std;
}

static void client_free(zend_object *obj)
{
	ratchet_client_t *c = client_from(obj);

	client_release(c);

	for (uint32_t i = 0; i < c->node_count; i++) {
		zend_string_release(c->nodes[i].host);
	}

	if (c->nodes != NULL) {
		efree(c->nodes);
	}

	if (c->pool_key != NULL) {
		zend_string_release(c->pool_key);
	}

	if (c->cert_file != NULL) {
		zend_string_release(c->cert_file);
	}

	if (c->key_file != NULL) {
		zend_string_release(c->key_file);
	}

	if (c->ca_file != NULL) {
		zend_string_release(c->ca_file);
	}

	if (c->server_id != NULL) {
		zend_string_release(c->server_id);
	}

	zend_object_std_dtor(obj);
}

void ratchet_client_minit(void)
{
	ratchet_ce_client->create_object = client_create;

	memcpy(&client_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	client_handlers.offset = offsetof(ratchet_client_t, std);
	client_handlers.free_obj = client_free;
	client_handlers.clone_obj = NULL;
}

/* Read a string property of a TlsConfig. NULL with an exception when it is not set. */
static zend_string *tls_file(zend_object *tls, const char *name, size_t len)
{
	zval rv;
	zval *zv = zend_read_property(ratchet_ce_tls_config, tls, name, len, 0, &rv);

	if (EG(exception) || Z_TYPE_P(zv) != IS_STRING) {
		return NULL;
	}

	return zend_string_copy(Z_STR_P(zv));
}

/* Read the nodes argument into the client. False with an exception for a bad list. */
static bool client_read_nodes(ratchet_client_t *c, HashTable *nodes)
{
	uint32_t count = zend_hash_num_elements(nodes);
	zval *entry;

	if (count == 0) {
		zend_argument_value_error(1, "must not be empty");
		return false;
	}

	c->nodes = ecalloc(count, sizeof(ratchet_node_t));

	ZEND_HASH_FOREACH_VAL(nodes, entry) {
		zend_string *host = NULL;
		zend_long port = 0;

		ZVAL_DEREF(entry);

		if (Z_TYPE_P(entry) == IS_STRING) {
			if (!ratchet_host_port_parse(Z_STRVAL_P(entry), Z_STRLEN_P(entry), 1, &host, &port)) {
				return false;
			}
		} else if (Z_TYPE_P(entry) == IS_OBJECT && Z_OBJCE_P(entry) == ratchet_ce_node_address) {
			zval rv_host, rv_port;
			zval *zh = zend_read_property(ratchet_ce_node_address, Z_OBJ_P(entry),
			                              ZEND_STRL("host"), 0, &rv_host);
			zval *zp = zend_read_property(ratchet_ce_node_address, Z_OBJ_P(entry),
			                              ZEND_STRL("port"), 0, &rv_port);

			if (EG(exception) || Z_TYPE_P(zh) != IS_STRING || Z_TYPE_P(zp) != IS_LONG) {
				return false;
			}

			host = zend_string_copy(Z_STR_P(zh));
			port = Z_LVAL_P(zp);
		} else {
			zend_argument_type_error(
			    1, "must hold only strings and RatchetRelay\\NodeAddress objects, %s found",
			    zend_zval_value_name(entry));
			return false;
		}

		c->nodes[c->node_count].host = host;
		c->nodes[c->node_count].port = (uint16_t) port;
		c->node_count++;
	} ZEND_HASH_FOREACH_END();

	return true;
}

/* Clients with the same key can use the same connection. */
static zend_string *client_pool_key(const ratchet_client_t *c)
{
	smart_str key = {0};

	for (uint32_t i = 0; i < c->node_count; i++) {
		smart_str_append(&key, c->nodes[i].host);
		smart_str_appendc(&key, '\0');
		smart_str_append_unsigned(&key, c->nodes[i].port);
		smart_str_appendc(&key, '\0');
	}

	smart_str_appendc(&key, '\0');
	smart_str_append(&key, c->cert_file);
	smart_str_appendc(&key, '\0');
	smart_str_append(&key, c->key_file);
	smart_str_appendc(&key, '\0');
	smart_str_append(&key, c->ca_file);
	smart_str_appendc(&key, '\0');
	smart_str_append(&key, c->server_id);
	smart_str_appendc(&key, '\0');
	smart_str_append_unsigned(&key, c->max_redirects);

	return smart_str_extract(&key);
}

ZEND_METHOD(RatchetRelay_Client, __construct)
{
	HashTable *nodes;
	zval *tls;
	zend_string *server_id;
	zend_long timeout_ms = 10000;
	zend_long max_redirects = 5;
	bool persistent = true;

	ZEND_PARSE_PARAMETERS_START(3, 6)
		Z_PARAM_ARRAY_HT(nodes)
		Z_PARAM_OBJECT_OF_CLASS(tls, ratchet_ce_tls_config)
		Z_PARAM_PATH_STR(server_id)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG(timeout_ms)
		Z_PARAM_LONG(max_redirects)
		Z_PARAM_BOOL(persistent)
	ZEND_PARSE_PARAMETERS_END();

	ratchet_client_t *c = client_from(Z_OBJ_P(ZEND_THIS));

	if (c->constructed) {
		zend_throw_error(NULL, "RatchetRelay\\Client is already constructed");
		RETURN_THROWS();
	}

	if (!ratchet_server_identity_check(server_id, 3)) {
		RETURN_THROWS();
	}

	if (timeout_ms < 1 || timeout_ms > UINT32_MAX) {
		zend_argument_value_error(4, "must be from 1 to %u", UINT32_MAX);
		RETURN_THROWS();
	}

	if (max_redirects < 1 || max_redirects > UINT32_MAX) {
		zend_argument_value_error(5, "must be from 1 to %u", UINT32_MAX);
		RETURN_THROWS();
	}

	/* From here the object owns what it reads: client_free releases it, also after a throw. */
	c->constructed = true;
	c->closed = true;

	if (!client_read_nodes(c, nodes)) {
		RETURN_THROWS();
	}

	c->cert_file = tls_file(Z_OBJ_P(tls), ZEND_STRL("certFile"));
	c->key_file = tls_file(Z_OBJ_P(tls), ZEND_STRL("keyFile"));
	c->ca_file = tls_file(Z_OBJ_P(tls), ZEND_STRL("caFile"));

	if (c->cert_file == NULL || c->key_file == NULL || c->ca_file == NULL) {
		if (!EG(exception)) {
			zend_argument_value_error(2, "must be a constructed RatchetRelay\\TlsConfig");
		}

		RETURN_THROWS();
	}

	c->server_id = zend_string_copy(server_id);
	c->timeout_ms = (uint32_t) timeout_ms;
	c->max_redirects = (uint32_t) max_redirects;
	c->persistent = persistent && RATCHET_G(persistent);
	c->pool_key = client_pool_key(c);

	rrc_status_t rc = client_open(c);

	if (rc != RRC_OK) {
		throw_connect(c, rc);
		RETURN_THROWS();
	}

	c->closed = false;
}

/* The client of a method call, or NULL with an Error when it is closed or was never constructed. */
static ratchet_client_t *client_open_this(zend_object *obj)
{
	ratchet_client_t *c = client_from(obj);

	if (c->closed || !c->constructed) {
		zend_throw_error(NULL, "RatchetRelay\\Client is closed");
		return NULL;
	}

	return c;
}

ZEND_METHOD(RatchetRelay_Client, send)
{
	zend_string *topic;
	zval *message;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_OBJECT_OF_CLASS(message, ratchet_ce_outgoing_message)
	ZEND_PARSE_PARAMETERS_END();

	ratchet_client_t *c = client_open_this(Z_OBJ_P(ZEND_THIS));

	if (c == NULL) {
		RETURN_THROWS();
	}

	zval rv_id, rv_value, rv_headers;
	zval *id = zend_read_property(ratchet_ce_outgoing_message, Z_OBJ_P(message), ZEND_STRL("id"), 0, &rv_id);
	zval *value =
	    zend_read_property(ratchet_ce_outgoing_message, Z_OBJ_P(message), ZEND_STRL("value"), 0, &rv_value);
	zval *list = zend_read_property(ratchet_ce_outgoing_message, Z_OBJ_P(message), ZEND_STRL("headers"), 0,
	                                &rv_headers);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	/*
	 * Views into the headers of the message, which hold their strings for the whole call. The
	 * constructor of OutgoingMessage checked them. A name of digits alone is an int key: write it out.
	 */
	rrc_header_t headers[RRC_HEADERS_MAX];
	char numbers[RRC_HEADERS_MAX][MAX_LENGTH_OF_LONG + 1];
	size_t header_count = 0;

	if (Z_TYPE_P(list) != IS_ARRAY || zend_hash_num_elements(Z_ARRVAL_P(list)) > RRC_HEADERS_MAX) {
		zend_argument_value_error(2, "must be an OutgoingMessage that was constructed");
		RETURN_THROWS();
	}

	zend_ulong index;
	zend_string *key;
	zval *hvalue;

	ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(list), index, key, hvalue) {
		rrc_header_t *h = &headers[header_count];

		if (key != NULL) {
			h->name = ZSTR_VAL(key);
			h->name_len = ZSTR_LEN(key);
		} else {
			int len = snprintf(numbers[header_count], sizeof(numbers[0]), ZEND_LONG_FMT,
			                   (zend_long) index);

			h->name = numbers[header_count];
			h->name_len = (size_t) len;
		}

		h->value = Z_STRLEN_P(hvalue) != 0 ? (const uint8_t *) Z_STRVAL_P(hvalue) : NULL;
		h->value_len = Z_STRLEN_P(hvalue);
		header_count++;
	} ZEND_HASH_FOREACH_END();

	const uint8_t *id_bytes = ratchet_message_id_bytes(Z_OBJ_P(id));
	uint8_t any = 0;

	for (size_t i = 0; i < RRC_ID_BYTES; i++) {
		any |= id_bytes[i];
	}

	if (any == 0) {
		zend_argument_value_error(2, "must have a message id that was made by MessageId");
		RETURN_THROWS();
	}

	rrc_status_t rc = client_open(c);

	if (rc != RRC_OK) {
		throw_connect(c, rc);
		RETURN_THROWS();
	}

	if (Z_STRLEN_P(value) >= c->info.max_frame_bytes) {
		zend_argument_value_error(2, "must fit in a frame of the server (%u bytes)",
		                          c->info.max_frame_bytes);
		RETURN_THROWS();
	}

	int result = RRC_PUBLISH_OK;

	rc = rrc_publish(c->conn, ZSTR_VAL(topic), id_bytes, NULL, 0, Z_STRVAL_P(value),
	                 Z_STRLEN_P(value), header_count != 0 ? headers : NULL, header_count, &result);

	/*
	 * The server closes a connection that was silent for too long, and nothing answers its pings
	 * while PHP does other work or the connection waits in the pool. The message id makes a second
	 * send safe, so connect again and send once more.
	 */
	if (rc == RRC_ERR_IO) {
		client_drop(c);
		rc = client_connect(c);

		if (rc != RRC_OK) {
			throw_connect(c, rc);
			RETURN_THROWS();
		}

		rc = rrc_publish(c->conn, ZSTR_VAL(topic), id_bytes, NULL, 0, Z_STRVAL_P(value),
		                 Z_STRLEN_P(value), header_count != 0 ? headers : NULL, header_count,
		                 &result);
	}

	if (rc == RRC_OK || rc == RRC_ERR_SERVER || rc == RRC_ERR_REJECTED) {
		c->last_reply = zend_hrtime();
	}

	if (rc == RRC_OK) {
		RETURN_OBJ_COPY(zend_enum_get_case_cstr(
		    ratchet_ce_publish_result, result == RRC_PUBLISH_CONFLICT ? "Duplicate" : "Published"));
	}

	if (rc == RRC_ERR_ARG) {
		zend_argument_value_error(
		    1, "must be a valid topic name, and the message must fit in a frame of the server");
		RETURN_THROWS();
	}

	char what[RRC_TOPIC_NAME_MAX + 32];
	int server_error = rrc_last_server_error(c->conn);
	rrc_rejection_t rejection = *rrc_last_rejection(c->conn);

	snprintf(what, sizeof(what), "publish to %s", ZSTR_VAL(topic));

	if (status_breaks(rc)) {
		client_drop(c);
	} else if (rc == RRC_ERR_SERVER &&
	           (server_error == RRC_SRV_BUSY || server_error == RRC_SRV_STOPPING)) {
		client_move_on(c);
	}

	ratchet_throw_status(rc, server_error, &rejection, what);
}

ZEND_METHOD(RatchetRelay_Client, subscribe)
{
	zend_string *topic, *name;
	zval *options = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_PATH_STR(name)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(options, ratchet_ce_subscribe_options)
	ZEND_PARSE_PARAMETERS_END();

	ratchet_client_t *c = client_open_this(Z_OBJ_P(ZEND_THIS));

	if (c == NULL) {
		RETURN_THROWS();
	}

	/* The subscription copies what it needs: it outlives a close of the client. */
	ratchet_dial_t dial = {
		.nodes = c->nodes,
		.node_count = c->node_count,
		.first_node = c->first_node,
		.cert_file = c->cert_file,
		.key_file = c->key_file,
		.ca_file = c->ca_file,
		.server_id = c->server_id,
		.timeout_ms = c->timeout_ms,
		.max_redirects = c->max_redirects,
	};

	if (!ratchet_subscription_open(return_value, &dial, topic, name, options)) {
		RETURN_THROWS();
	}
}

bool ratchet_server_identity_check(const zend_string *server_id, uint32_t arg_num)
{
	const char *star = memchr(ZSTR_VAL(server_id), '*', ZSTR_LEN(server_id));

	if (ZSTR_LEN(server_id) == 0) {
		zend_argument_value_error(arg_num, "must not be empty");
		return false;
	}

	if (star != NULL && (ZSTR_LEN(server_id) == 1 ||
	                     star != ZSTR_VAL(server_id) + ZSTR_LEN(server_id) - 1)) {
		zend_argument_value_error(
		    arg_num, "must be a SPIFFE ID, or a prefix of one that ends in its only \"*\"");
		return false;
	}

	return true;
}

void ratchet_client_options(zend_object *obj, const rrc_conn_t *conn, rrc_options_t *opts)
{
	const ratchet_client_t *c = client_from(obj);

	memset(opts, 0, sizeof(*opts));
	opts->host = rrc_peer_host(conn);
	opts->port = rrc_peer_port(conn);
	opts->cert_file = ZSTR_VAL(c->cert_file);
	opts->key_file = ZSTR_VAL(c->key_file);
	opts->ca_file = ZSTR_VAL(c->ca_file);
	opts->server_id = ZSTR_VAL(c->server_id);
	opts->timeout_ms = c->timeout_ms;
	opts->max_redirects = c->max_redirects;
}

bool ratchet_client_check_open(zend_object *obj)
{
	return client_open_this(obj) != NULL;
}

rrc_conn_t *ratchet_client_acquire(zend_object *obj)
{
	ratchet_client_t *c = client_open_this(obj);

	if (c == NULL) {
		return NULL;
	}

	rrc_status_t rc = client_open(c);

	if (rc == RRC_OK &&
	    (c->last_reply == 0 || zend_hrtime() - c->last_reply >= RATCHET_IDLE_CHECK_NS)) {
		rrc_topic_info_t *topics = NULL;
		size_t count = 0;
		rrc_status_t check = rrc_topic_list(c->conn, RATCHET_CHECK_TOPIC, &topics, &count);

		rrc_topic_free(topics);

		if (check == RRC_OK || check == RRC_ERR_SERVER) {
			c->last_reply = zend_hrtime();
		} else {
			client_drop(c);
			rc = client_connect(c);
		}
	}

	if (rc != RRC_OK) {
		throw_connect(c, rc);
		return NULL;
	}

	return c->conn;
}

bool ratchet_client_finish(zend_object *obj, rrc_status_t rc, const char *what, unsigned flags)
{
	ratchet_client_t *c = client_from(obj);

	if (rc == RRC_OK || rc == RRC_ERR_SERVER || rc == RRC_ERR_REJECTED) {
		c->last_reply = zend_hrtime();
	}

	if (rc == RRC_OK) {
		return true;
	}

	int server_error = c->conn != NULL ? rrc_last_server_error(c->conn) : RRC_SRV_NONE;
	rrc_rejection_t rejection = {0};

	if (c->conn != NULL) {
		rejection = *rrc_last_rejection(c->conn);
	}

	if (status_breaks(rc)) {
		client_drop(c);
	} else if (rc == RRC_ERR_SERVER &&
	           (server_error == RRC_SRV_STOPPING ||
	            (server_error == RRC_SRV_BUSY && (flags & RATCHET_FINISH_MOVE_ON_BUSY) != 0))) {
		client_move_on(c);
	}

	if (rc == RRC_ERR_SERVER && (flags & RATCHET_FINISH_STALE) != 0 &&
	    (server_error == RRC_SRV_TOPIC_VERSION || server_error == RRC_SRV_ACL_VERSION)) {
		zend_throw_exception_ex(ratchet_ce_stale_version_exception, 0, "%s: %s", what,
		                        rrc_server_strerror(server_error));
		return false;
	}

	ratchet_throw_status(rc, server_error, &rejection, what);
	return false;
}

ZEND_METHOD(RatchetRelay_Client, serverLimits)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_client_t *c = client_open_this(Z_OBJ_P(ZEND_THIS));

	if (c == NULL) {
		RETURN_THROWS();
	}

	ratchet_server_limits_new(return_value, &c->info);
}

ZEND_METHOD(RatchetRelay_Client, close)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_client_t *c = client_from(Z_OBJ_P(ZEND_THIS));

	client_release(c);
	c->closed = true;
}
