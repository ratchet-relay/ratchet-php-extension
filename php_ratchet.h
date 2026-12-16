#ifndef PHP_RATCHET_H
#define PHP_RATCHET_H

/* The PHP client for Ratchet Server, built on librr_client. */

#include "php.h"

#include <ratchet/client/rr_client.h>

extern zend_module_entry ratchet_module_entry;
#define phpext_ratchet_ptr &ratchet_module_entry

#define PHP_RATCHET_VERSION "0.1.0"

/* One idle connection of the process, kept for the next client with the same key. */
typedef struct ratchet_idle {
	rrc_conn_t *conn;
	pid_t pid; /* the process that opened it: a forked child must not use or close it */
	struct ratchet_idle *next;
} ratchet_idle_t;

ZEND_BEGIN_MODULE_GLOBALS(ratchet)
	bool persistent;          /* ratchet.persistent */
	zend_long max_persistent; /* ratchet.max_persistent, -1 for no limit */
	HashTable pool;           /* pool key => the first ratchet_idle_t of a list */
	zend_long pool_count;     /* the idle connections in the pool */
ZEND_END_MODULE_GLOBALS(ratchet)

ZEND_EXTERN_MODULE_GLOBALS(ratchet)
#define RATCHET_G(v) ZEND_MODULE_GLOBALS_ACCESSOR(ratchet, v)

#if defined(ZTS) && defined(COMPILE_DL_RATCHET)
ZEND_TSRMLS_CACHE_EXTERN()
#endif

extern zend_class_entry *ratchet_ce_client;
extern zend_class_entry *ratchet_ce_tls_config;
extern zend_class_entry *ratchet_ce_node_address;
extern zend_class_entry *ratchet_ce_server_limits;
extern zend_class_entry *ratchet_ce_outgoing_message;
extern zend_class_entry *ratchet_ce_message_id;
extern zend_class_entry *ratchet_ce_publish_result;
extern zend_class_entry *ratchet_ce_subscription;
extern zend_class_entry *ratchet_ce_batch;
extern zend_class_entry *ratchet_ce_incoming_message;
extern zend_class_entry *ratchet_ce_seek_position;
extern zend_class_entry *ratchet_ce_subscribe_options;
extern zend_class_entry *ratchet_ce_start_position;
extern zend_class_entry *ratchet_ce_subscription_ended_exception;
extern zend_class_entry *ratchet_ce_exception;
extern zend_class_entry *ratchet_ce_connection_exception;
extern zend_class_entry *ratchet_ce_tls_exception;
extern zend_class_entry *ratchet_ce_server_exception;
extern zend_class_entry *ratchet_ce_rejected_exception;
extern zend_class_entry *ratchet_ce_error_code;
extern zend_class_entry *ratchet_ce_stale_version_exception;
extern zend_class_entry *ratchet_ce_created_but_not_read_exception;
extern zend_class_entry *ratchet_ce_admin;
extern zend_class_entry *ratchet_ce_topics;
extern zend_class_entry *ratchet_ce_topic_options;
extern zend_class_entry *ratchet_ce_encryption;
extern zend_class_entry *ratchet_ce_retention;
extern zend_class_entry *ratchet_ce_topic_info;
extern zend_class_entry *ratchet_ce_topic_change;
extern zend_class_entry *ratchet_ce_extension_change;
extern zend_class_entry *ratchet_ce_topic_setting;
extern zend_class_entry *ratchet_ce_update_impact;
extern zend_class_entry *ratchet_ce_delete_impact;
extern zend_class_entry *ratchet_ce_extension_impact;
extern zend_class_entry *ratchet_ce_sampled_message;
extern zend_class_entry *ratchet_ce_acls;
extern zend_class_entry *ratchet_ce_acl_table;
extern zend_class_entry *ratchet_ce_acl_rule;
extern zend_class_entry *ratchet_ce_acl_action;
extern zend_class_entry *ratchet_ce_acl_change;
extern zend_class_entry *ratchet_ce_extensions;
extern zend_class_entry *ratchet_ce_extension_reply;
extern zend_class_entry *ratchet_ce_protobuf_schemas;
extern zend_class_entry *ratchet_ce_schema_state;
extern zend_class_entry *ratchet_ce_schema_version;
extern zend_class_entry *ratchet_ce_protobuf_schema;
extern zend_class_entry *ratchet_ce_compiled_schema;
extern zend_class_entry *ratchet_ce_violation_code;
extern zend_class_entry *ratchet_ce_message_violation;
extern zend_class_entry *ratchet_ce_extension_command_exception;
extern zend_class_entry *ratchet_ce_schema_compile_exception;
extern zend_class_entry *ratchet_ce_cluster;
extern zend_class_entry *ratchet_ce_nodes;
extern zend_class_entry *ratchet_ce_wait_for;
extern zend_class_entry *ratchet_ce_node_info;
extern zend_class_entry *ratchet_ce_node_health;
extern zend_class_entry *ratchet_ce_health_state;
extern zend_class_entry *ratchet_ce_health_reason;
extern zend_class_entry *ratchet_ce_cluster_health;
extern zend_class_entry *ratchet_ce_data_groups;
extern zend_class_entry *ratchet_ce_data_group_info;
extern zend_class_entry *ratchet_ce_settings;
extern zend_class_entry *ratchet_ce_setting_result;
extern zend_class_entry *ratchet_ce_cluster_settings;
extern zend_class_entry *ratchet_ce_cluster_founder;
extern zend_class_entry *ratchet_ce_change_pending_exception;
extern zend_class_entry *ratchet_ce_founding_incomplete_exception;
extern zend_class_entry *ratchet_ce_leader_transfer_failed_exception;
extern zend_class_entry *ratchet_ce_node_holds_member_list_exception;

/* Set the object handlers of the classes with a struct of their own. Called once, in MINIT. */
void ratchet_client_minit(void);
void ratchet_message_id_minit(void);
void ratchet_consumer_minit(void);

/* One node of a client: a host without brackets and a port. */
typedef struct ratchet_node {
	zend_string *host;
	uint16_t port;
} ratchet_node_t;

/* What a connection of a client needs: its nodes, TLS files, server identity and limits. */
typedef struct ratchet_dial {
	ratchet_node_t *nodes;
	uint32_t node_count;
	uint32_t first_node; /* the node that a connect tries first */
	zend_string *cert_file;
	zend_string *key_file;
	zend_string *ca_file;
	zend_string *server_id;
	uint32_t timeout_ms;
	uint32_t max_redirects;
} ratchet_dial_t;

/*
 * Open a Subscription object in rv: copy what dial holds, subscribe, and return true. False with
 * an exception when the arguments are not valid or the open fails. options may be NULL.
 */
bool ratchet_subscription_open(zval *rv, const ratchet_dial_t *dial, zend_string *topic,
                               zend_string *name, zval *options);

/* Close every idle connection of a pool list. The destructor of the pool. */
void ratchet_pool_list_free(zval *zv);

/* The longest host of a node: RRC_NODE_HOST_MAX. */
#define RATCHET_HOST_MAX RRC_NODE_HOST_MAX

/*
 * Check a host and a port as NodeAddress does. On success *host is a new string without brackets.
 * On failure a ValueError for argument arg_num is thrown and false is returned.
 */
bool ratchet_host_check(const char *host, size_t len, zend_long port, uint32_t arg_num,
                        zend_string **out);

/* Parse "host:port" or "[ipv6]:port". On failure a ValueError for arg_num is thrown. */
bool ratchet_host_port_parse(const char *text, size_t len, uint32_t arg_num, zend_string **host,
                             zend_long *port);

/* Read a NodeAddress object. The host is not copied. False with an exception when it is not set. */
bool ratchet_node_address_read(zval *address, zend_string **host, zend_long *port);

/* Make a NodeAddress object. */
void ratchet_node_address_new(zval *rv, const char *host, uint16_t port);

/*
 * Check a server identity as Client does: not empty, and a "*" only as the last character of a
 * longer text. False with a ValueError for argument arg_num.
 */
bool ratchet_server_identity_check(const zend_string *server_id, uint32_t arg_num);

/*
 * Read the three files of a TlsConfig object. The strings are not copied. False with an exception
 * when the object is not constructed.
 */
bool ratchet_tls_files(zval *tls, zend_string **cert, zend_string **key, zend_string **ca);

/* Make a service object of class ce that uses the connection of a Client object. */
void ratchet_service_new(zval *rv, zend_class_entry *ce, zend_object *client);

/* The Client object of a service object. NULL with an exception when it was not made here. */
zend_object *ratchet_service_client(zval *service);

/* After the classes are registered: the object handlers of CompiledSchema. */
void ratchet_protobuf_minit(void);

/* The 16 bytes of a MessageId object. */
const uint8_t *ratchet_message_id_bytes(zend_object *obj);

/* Make a MessageId object from 16 bytes. */
void ratchet_message_id_new(zval *rv, const uint8_t *bytes);

/*
 * Add a header of a received message to its name => value array. A name that repeats in any case
 * (stored by a server older than ratchet-server 21405ea) keeps its first spelling and value.
 */
void ratchet_header_add(HashTable *headers, const rrc_header_t *h);

/*
 * The value of the first header of a name => value array whose name equals this one in any ASCII
 * case, NULL when there is none.
 */
zval *ratchet_header_find(HashTable *headers, zend_string *name);

/* True when a Client object is open. False with an Error when it is closed. */
bool ratchet_client_check_open(zend_object *client);

/*
 * The connection of a Client object for one request that must not be sent twice. A connection that
 * was silent for a while is first asked a question that changes nothing, and replaced when no
 * answer comes. NULL with an exception when the client is closed or cannot connect.
 */
rrc_conn_t *ratchet_client_acquire(zend_object *client);

/* The flags of ratchet_client_finish. */
#define RATCHET_FINISH_STALE 1u /* TOPIC_VERSION and ACL_VERSION throw a StaleVersionException */
#define RATCHET_FINISH_MOVE_ON_BUSY 2u /* BUSY: the next request goes to another node */

/*
 * The end of a request on the connection of ratchet_client_acquire. True for RRC_OK. Else it
 * throws for the status (what says what failed) and returns false. flags is 0 or a sum of
 * RATCHET_FINISH_*. RATCHET_FINISH_MOVE_ON_BUSY is for a request that the group of the topic
 * answers: a node that does not have that group open answers BUSY until an admin repairs it.
 */
bool ratchet_client_finish(zend_object *client, rrc_status_t rc, const char *what,
                           unsigned flags);

/*
 * The options of a new connection with the files and the timeouts of a Client object, to the node
 * that conn is on. The strings belong to the client and to conn.
 */
void ratchet_client_options(zend_object *client, const rrc_conn_t *conn, rrc_options_t *opts);

/*
 * The constructor of a result value: one argument per property, in the order the class declares
 * them. An argument left out takes its default from the stub. The types of the properties check
 * the arguments.
 */
void ratchet_value_construct(INTERNAL_FUNCTION_PARAMETERS);

/* The body of an accessor: returns the private property of that name. It takes no argument. */
void ratchet_property_read(INTERNAL_FUNCTION_PARAMETERS, const char *name, size_t len);

/* An accessor method: the properties are private, a program reads a value through its method. */
#define RATCHET_ACCESSOR(cls, method, property)                                              \
	ZEND_METHOD(cls, method)                                                                 \
	{                                                                                        \
		ratchet_property_read(INTERNAL_FUNCTION_PARAM_PASSTHRU, ZEND_STRL(property));        \
	}

/* Make a ServerLimits object from what the server sent. */
void ratchet_server_limits_new(zval *rv, const rrc_server_info_t *info);

/*
 * Throw the exception of a failed library call. what says what failed ("publish to orders").
 * server_error and rejection are read only for RRC_ERR_SERVER and RRC_ERR_REJECTED; rejection may
 * be NULL. RRC_ERR_ARG is not handled here: the caller throws a ValueError for its argument.
 */
void ratchet_throw_status(rrc_status_t rc, int server_error, const rrc_rejection_t *rejection,
                          const char *what);

/*
 * Throw SubscriptionEndedException. server_error is the code with which the server ended the
 * subscription, RRC_SRV_NONE when the program closed it. what names the subscription.
 */
void ratchet_throw_subscription_ended(int server_error, const char *what);

#endif /* PHP_RATCHET_H */
