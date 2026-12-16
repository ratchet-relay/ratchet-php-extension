/*
 * RatchetRelay\Messaging\Subscription, and the Batch, IncomingMessage, SeekPosition and SubscribeOptions
 * around it: consuming, on the consumer of librr_client.
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <inttypes.h>
#include <unistd.h>

#include "php.h"
#include "Zend/zend_enum.h"
#include "Zend/zend_exceptions.h"
#include "Zend/zend_hrtime.h"
#include "Zend/zend_interfaces.h"
#include "ext/date/php_date.h"
#include "php_ratchet.h"

/*
 * The longest wait in one call of the library. The time limit and pcntl signal handlers run only
 * between two calls, so this bounds how late they run.
 */
#define WAIT_STEP_MS 1000u

/* The pause between two tries to open a subscription, doubled after each up to the maximum. */
#define PAUSE_FIRST_MS 50u
#define PAUSE_MAX_MS 1000u

#define NS_PER_MS ((zend_hrtime_t) 1000000u)

/*
 * A seek right after a subscribe is refused with BAD_REQUEST until the server has made the new
 * consumer the active one: a few milliseconds on one node. A seek on a consumer that is new and
 * has not shown that it is active is tried again for this long. A standby is refused for good
 * only after it.
 */
#define SEEK_SETTLE_MS 1000u

/* A take() timeout at or above this, about 100 years, does not end. */
#define TIMEOUT_ENDLESS_MS ((zend_long) 100 * 365 * 86400 * 1000)

/* "subscription NAME of TOPIC": the longest names and the words around them. */
#define WHAT_MAX (RRC_SUB_NAME_MAX + RRC_TOPIC_NAME_MAX + 32u)

static const char *const start_cases[] = {"Resume", "Earliest", "Latest"};

_Static_assert(RRC_START_RESUME == 0 && RRC_START_EARLIEST == 1 && RRC_START_LATEST == 2,
               "the StartPosition cases are in the order of RRC_START_*");

/* SeekPosition */

typedef struct ratchet_seek_position {
	uint8_t kind;   /* RRC_SEEK_* */
	uint64_t value; /* a sequence, or a time in microseconds */
	zend_object std;
} ratchet_seek_position_t;

static zend_object_handlers seek_position_handlers;

static ratchet_seek_position_t *seek_position_from(zend_object *obj)
{
	return (ratchet_seek_position_t *) ((char *) obj - offsetof(ratchet_seek_position_t, std));
}

static zend_object *seek_position_create(zend_class_entry *ce)
{
	ratchet_seek_position_t *p = zend_object_alloc(sizeof(ratchet_seek_position_t), ce);

	zend_object_std_init(&p->std, ce);
	object_properties_init(&p->std, ce);
	p->std.handlers = &seek_position_handlers;

	return &p->std;
}

static void seek_position_new(zval *rv, uint8_t kind, uint64_t value)
{
	object_init_ex(rv, ratchet_ce_seek_position);

	ratchet_seek_position_t *p = seek_position_from(Z_OBJ_P(rv));

	p->kind = kind;
	p->value = value;
}

static HashTable *seek_position_debug_info(zend_object *obj, int *is_temp)
{
	const ratchet_seek_position_t *p = seek_position_from(obj);
	static const char *const kinds[] = {"sequence", "earliest", "latest", "time"};
	HashTable *ht = zend_new_array(2);
	zval zv;

	*is_temp = 1;
	ZVAL_STRING(&zv, p->kind <= RRC_SEEK_TIME ? kinds[p->kind] : "unknown");
	zend_hash_str_update(ht, ZEND_STRL("kind"), &zv);

	if (p->kind == RRC_SEEK_SEQUENCE) {
		ZVAL_LONG(&zv, (zend_long) p->value);
		zend_hash_str_update(ht, ZEND_STRL("sequence"), &zv);
	} else if (p->kind == RRC_SEEK_TIME) {
		ZVAL_LONG(&zv, (zend_long) p->value);
		zend_hash_str_update(ht, ZEND_STRL("timeMicros"), &zv);
	}

	return ht;
}

ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, earliest)
{
	ZEND_PARSE_PARAMETERS_NONE();

	seek_position_new(return_value, RRC_SEEK_EARLIEST, 0);
}

ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, latest)
{
	ZEND_PARSE_PARAMETERS_NONE();

	seek_position_new(return_value, RRC_SEEK_LATEST, 0);
}

ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, sequence)
{
	zend_long sequence;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(sequence)
	ZEND_PARSE_PARAMETERS_END();

	if (sequence < 1) {
		zend_argument_value_error(1, "must be 1 or more");
		RETURN_THROWS();
	}

	seek_position_new(return_value, RRC_SEEK_SEQUENCE, (uint64_t) sequence);
}

ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, time)
{
	zval *time;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(time, php_date_get_interface_ce())
	ZEND_PARSE_PARAMETERS_END();

	/* format() works on every DateTimeInterface, and throws for one that was not constructed. */
	zval format, text;

	ZVAL_STRINGL(&format, "U u", 3);
	zend_call_method_with_1_params(Z_OBJ_P(time), Z_OBJCE_P(time), NULL, "format", &text, &format);
	zval_ptr_dtor(&format);

	if (EG(exception)) {
		zval_ptr_dtor(&text);
		RETURN_THROWS();
	}

	long long seconds = 0;
	unsigned long micros = 0;
	bool parsed = Z_TYPE(text) == IS_STRING &&
	              sscanf(Z_STRVAL(text), "%lld %lu", &seconds, &micros) == 2 && micros < 1000000u;

	zval_ptr_dtor(&text);

	if (!parsed) {
		zend_argument_value_error(1, "must be a time that can be read");
		RETURN_THROWS();
	}

	if (seconds < 0) {
		zend_argument_value_error(1, "must not be before 1970");
		RETURN_THROWS();
	}

	if ((unsigned long long) seconds > ((uint64_t) ZEND_LONG_MAX - micros) / 1000000u) {
		zend_argument_value_error(1, "must be a time that counts in microseconds in 63 bits");
		RETURN_THROWS();
	}

	seek_position_new(return_value, RRC_SEEK_TIME, (uint64_t) seconds * 1000000u + micros);
}

/* SubscribeOptions */

ZEND_METHOD(RatchetRelay_Messaging_SubscribeOptions, __construct)
{
	zend_long messages = 0, bytes = 0;
	bool messages_null = true, bytes_null = true;
	zval *start = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 3)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(messages, messages_null)
		Z_PARAM_LONG_OR_NULL(bytes, bytes_null)
		Z_PARAM_OBJECT_OF_CLASS(start, ratchet_ce_start_position)
	ZEND_PARSE_PARAMETERS_END();

	if (!messages_null && (messages < 1 || messages > RRC_BATCH_MESSAGES_MAX)) {
		zend_argument_value_error(1, "must be from 1 to %u", RRC_BATCH_MESSAGES_MAX);
		RETURN_THROWS();
	}

	if (!bytes_null && (bytes < 1 || bytes > UINT32_MAX)) {
		zend_argument_value_error(2, "must be from 1 to %u", UINT32_MAX);
		RETURN_THROWS();
	}

	zend_class_entry *ce = ratchet_ce_subscribe_options;
	zend_object *this = Z_OBJ_P(ZEND_THIS);
	zval zv;

	/* A second call of the constructor fails on the first readonly property: stop there. */
	if (messages_null) {
		zend_update_property_null(ce, this, ZEND_STRL("batchMaxMessages"));
	} else {
		zend_update_property_long(ce, this, ZEND_STRL("batchMaxMessages"), messages);
	}

	if (EG(exception)) {
		RETURN_THROWS();
	}

	if (bytes_null) {
		zend_update_property_null(ce, this, ZEND_STRL("batchMaxBytes"));
	} else {
		zend_update_property_long(ce, this, ZEND_STRL("batchMaxBytes"), bytes);
	}

	if (EG(exception)) {
		RETURN_THROWS();
	}

	if (start == NULL) {
		ZVAL_OBJ(&zv, zend_enum_get_case_cstr(ratchet_ce_start_position, "Resume"));
		start = &zv;
	}

	zend_update_property(ce, this, ZEND_STRL("start"), start);
}

RATCHET_ACCESSOR(RatchetRelay_Messaging_SubscribeOptions, batchMaxMessages, "batchMaxMessages")
RATCHET_ACCESSOR(RatchetRelay_Messaging_SubscribeOptions, batchMaxBytes, "batchMaxBytes")
RATCHET_ACCESSOR(RatchetRelay_Messaging_SubscribeOptions, start, "start")

/* The options of the library from a SubscribeOptions object. False with an exception. */
static bool subscribe_options_read(zval *options, rrc_consumer_options_t *out)
{
	zend_class_entry *ce = ratchet_ce_subscribe_options;
	zval rv[3];
	zval *messages = zend_read_property(ce, Z_OBJ_P(options), ZEND_STRL("batchMaxMessages"), 0, &rv[0]);
	zval *bytes = zend_read_property(ce, Z_OBJ_P(options), ZEND_STRL("batchMaxBytes"), 0, &rv[1]);
	zval *start = zend_read_property(ce, Z_OBJ_P(options), ZEND_STRL("start"), 0, &rv[2]);

	if (EG(exception)) {
		return false;
	}

	out->batch_max_messages = Z_TYPE_P(messages) == IS_LONG ? (uint32_t) Z_LVAL_P(messages) : 0;
	out->batch_max_bytes = Z_TYPE_P(bytes) == IS_LONG ? (uint32_t) Z_LVAL_P(bytes) : 0;
	out->start = RRC_START_RESUME;

	if (Z_TYPE_P(start) == IS_OBJECT) {
		zend_string *name = Z_STR_P(zend_enum_fetch_case_name(Z_OBJ_P(start)));

		for (uint32_t i = 0; i < sizeof(start_cases) / sizeof(start_cases[0]); i++) {
			if (zend_string_equals_cstr(name, start_cases[i], strlen(start_cases[i]))) {
				out->start = i;
			}
		}
	}

	return true;
}

/* IncomingMessage */

typedef struct ratchet_incoming_message {
	uint64_t sequence;
	uint64_t commit_time_us;
	uint32_t schema_version;
	bool redelivered;
	bool txn_first;
	bool txn_last;
	uint8_t message_id[RRC_ID_BYTES];
	zend_string *value;
	zend_array *headers; /* name => value, the empty array when there are none */
	zend_object std;
} ratchet_incoming_message_t;

static zend_object_handlers incoming_message_handlers;

static ratchet_incoming_message_t *incoming_message_from(zend_object *obj)
{
	return (ratchet_incoming_message_t *) ((char *) obj - offsetof(ratchet_incoming_message_t, std));
}

static zend_object *incoming_message_create(zend_class_entry *ce)
{
	ratchet_incoming_message_t *d = zend_object_alloc(sizeof(ratchet_incoming_message_t), ce);

	zend_object_std_init(&d->std, ce);
	object_properties_init(&d->std, ce);
	d->std.handlers = &incoming_message_handlers;

	return &d->std;
}

static void incoming_message_free(zend_object *obj)
{
	ratchet_incoming_message_t *d = incoming_message_from(obj);

	if (d->value != NULL) {
		zend_string_release(d->value);
	}

	if (d->headers != NULL) {
		zend_array_release(d->headers);
	}

	zend_object_std_dtor(obj);
}

/* An IncomingMessage with a copy of a message of the library. */
static void incoming_message_new(zval *rv, const rrc_message_t *m)
{
	object_init_ex(rv, ratchet_ce_incoming_message);

	ratchet_incoming_message_t *d = incoming_message_from(Z_OBJ_P(rv));

	d->sequence = m->sequence;
	d->commit_time_us = m->commit_time_us;
	d->schema_version = m->payload_tag;
	d->redelivered = m->redelivered != 0;
	d->txn_first = m->txn_first != 0;
	d->txn_last = m->txn_last != 0;
	memcpy(d->message_id, m->message_id, RRC_ID_BYTES);
	d->value = m->value_len != 0 ? zend_string_init((const char *) m->value, m->value_len, 0)
	                             : ZSTR_EMPTY_ALLOC();

	if (m->header_count == 0) {
		d->headers = (zend_array *) &zend_empty_array;
		return;
	}

	d->headers = zend_new_array((uint32_t) m->header_count);

	for (size_t i = 0; i < m->header_count; i++) {
		rrc_header_t h;
		zval zv;

		/* The index is below header_count and m is not NULL: it cannot fail. */
		if (rrc_message_header(m, i, &h) != RRC_OK) {
			continue;
		}

		/* A name that repeats (a server that still took one) keeps its first value. */
		if (zend_symtable_str_exists(d->headers, h.name, h.name_len)) {
			continue;
		}

		ZVAL_STRINGL_FAST(&zv, h.value_len != 0 ? (const char *) h.value : "", h.value_len);
		zend_symtable_str_update(d->headers, h.name, h.name_len, &zv);
	}
}

/* A DateTimeImmutable in UTC, to the microsecond. */
static void commit_time_new(zval *rv, uint64_t us)
{
	char at[48];
	int len = snprintf(at, sizeof(at), "@%" PRIu64 ".%06u", us / 1000000u,
	                   (unsigned) (us % 1000000u));

	php_date_instantiate(php_date_get_immutable_ce(), rv);
	php_date_initialize(Z_PHPDATE_P(rv), at, (size_t) len, NULL, NULL, 0);
}

static HashTable *incoming_message_debug_info(zend_object *obj, int *is_temp)
{
	const ratchet_incoming_message_t *d = incoming_message_from(obj);
	HashTable *ht = zend_new_array(8);
	zval zv;

	*is_temp = 1;
	ZVAL_LONG(&zv, (zend_long) d->sequence);
	zend_hash_str_update(ht, ZEND_STRL("sequence"), &zv);
	commit_time_new(&zv, d->commit_time_us);
	zend_hash_str_update(ht, ZEND_STRL("commitTime"), &zv);
	ratchet_message_id_new(&zv, d->message_id);
	zend_hash_str_update(ht, ZEND_STRL("messageId"), &zv);
	ZVAL_STR_COPY(&zv, d->value);
	zend_hash_str_update(ht, ZEND_STRL("value"), &zv);
	ZVAL_ARR(&zv, zend_array_dup(d->headers));
	zend_hash_str_update(ht, ZEND_STRL("headers"), &zv);
	ZVAL_LONG(&zv, d->schema_version);
	zend_hash_str_update(ht, ZEND_STRL("schemaVersion"), &zv);
	ZVAL_BOOL(&zv, d->redelivered);
	zend_hash_str_update(ht, ZEND_STRL("redelivered"), &zv);
	ZVAL_BOOL(&zv, d->txn_first);
	zend_hash_str_update(ht, ZEND_STRL("transactionStart"), &zv);
	ZVAL_BOOL(&zv, d->txn_last);
	zend_hash_str_update(ht, ZEND_STRL("transactionEnd"), &zv);

	return ht;
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, sequence)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG((zend_long) incoming_message_from(Z_OBJ_P(ZEND_THIS))->sequence);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, commitTime)
{
	ZEND_PARSE_PARAMETERS_NONE();

	commit_time_new(return_value, incoming_message_from(Z_OBJ_P(ZEND_THIS))->commit_time_us);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, messageId)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_message_id_new(return_value, incoming_message_from(Z_OBJ_P(ZEND_THIS))->message_id);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, value)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_STR_COPY(incoming_message_from(Z_OBJ_P(ZEND_THIS))->value);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, headers)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_array *headers = incoming_message_from(Z_OBJ_P(ZEND_THIS))->headers;

	/* The shared empty array is immutable: it must not be returned as a counted one. */
	if (zend_hash_num_elements(headers) == 0) {
		RETURN_EMPTY_ARRAY();
	}

	GC_ADDREF(headers);
	RETURN_ARR(headers);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, header)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	zval *value = zend_symtable_find(incoming_message_from(Z_OBJ_P(ZEND_THIS))->headers, name);

	if (value == NULL) {
		RETURN_NULL();
	}

	RETURN_COPY(value);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, schemaVersion)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_LONG(incoming_message_from(Z_OBJ_P(ZEND_THIS))->schema_version);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, isRedelivered)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(incoming_message_from(Z_OBJ_P(ZEND_THIS))->redelivered);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, isTransactionStart)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(incoming_message_from(Z_OBJ_P(ZEND_THIS))->txn_first);
}

ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, isTransactionEnd)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_BOOL(incoming_message_from(Z_OBJ_P(ZEND_THIS))->txn_last);
}

/* Subscription */

typedef struct ratchet_subscription {
	rrc_consumer_t *consumer; /* NULL when closed, ended, or lost until the next open */
	pid_t pid;                /* the process that opened consumer */
	/*
	 * The consumers opened so far. A batch acks only on the consumer it came from: the library
	 * counts its own epochs per consumer, so a batch of an earlier consumer could pass for one of
	 * the next.
	 */
	uint32_t opens;
	int reconnects;          /* rrc_consumer_reconnects of consumer when last read */
	zend_hrtime_t opened_at; /* when consumer was opened, or the library last reconnected it */
	bool active;             /* consumer delivered a batch or took a seek: it is the active one */
	bool closed;
	bool ended;   /* the server ended it for good, with end_code */
	int end_code;
	zend_string *topic;
	zend_string *name;
	rrc_consumer_options_t copts; /* start is RRC_START_RESUME after the first open */
	ratchet_dial_t dial;          /* copies of the strings and the nodes of the client */
	zend_object std;
} ratchet_subscription_t;

static zend_object_handlers subscription_handlers;

static ratchet_subscription_t *subscription_from(zend_object *obj)
{
	return (ratchet_subscription_t *) ((char *) obj - offsetof(ratchet_subscription_t, std));
}

static zend_object *subscription_create(zend_class_entry *ce)
{
	ratchet_subscription_t *s = zend_object_alloc(sizeof(ratchet_subscription_t), ce);

	zend_object_std_init(&s->std, ce);
	object_properties_init(&s->std, ce);
	s->std.handlers = &subscription_handlers;

	return &s->std;
}

/* Close the consumer. One that another process opened is that process's to close. */
static void sub_drop(ratchet_subscription_t *s)
{
	if (s->consumer != NULL && s->pid == getpid()) {
		rrc_consumer_close(s->consumer);
	}

	s->consumer = NULL;
}

static void subscription_free(zend_object *obj)
{
	ratchet_subscription_t *s = subscription_from(obj);
	ratchet_dial_t *d = &s->dial;

	sub_drop(s);

	for (uint32_t i = 0; i < d->node_count; i++) {
		zend_string_release(d->nodes[i].host);
	}

	if (d->nodes != NULL) {
		efree(d->nodes);
	}

	zend_string *strings[] = {s->topic, s->name, d->cert_file, d->key_file, d->ca_file,
	                          d->server_id};

	for (size_t i = 0; i < sizeof(strings) / sizeof(strings[0]); i++) {
		if (strings[i] != NULL) {
			zend_string_release(strings[i]);
		}
	}

	zend_object_std_dtor(obj);
}

static HashTable *subscription_debug_info(zend_object *obj, int *is_temp)
{
	const ratchet_subscription_t *s = subscription_from(obj);
	HashTable *ht = zend_new_array(3);
	zval zv;

	*is_temp = 1;

	if (s->topic != NULL) {
		ZVAL_STR_COPY(&zv, s->topic);
		zend_hash_str_update(ht, ZEND_STRL("topic"), &zv);
		ZVAL_STR_COPY(&zv, s->name);
		zend_hash_str_update(ht, ZEND_STRL("name"), &zv);
	}

	ZVAL_BOOL(&zv, s->closed || s->ended);
	zend_hash_str_update(ht, ZEND_STRL("ended"), &zv);

	return ht;
}

/* "subscription NAME of TOPIC", for the messages of exceptions. */
static const char *sub_what(const ratchet_subscription_t *s, char *buf, size_t len)
{
	snprintf(buf, len, "subscription %s of %s", ZSTR_VAL(s->name), ZSTR_VAL(s->topic));
	return buf;
}

/* The subscription of a method call. NULL with SubscriptionEndedException when it is over. */
static ratchet_subscription_t *sub_usable(zend_object *obj)
{
	ratchet_subscription_t *s = subscription_from(obj);
	char what[WHAT_MAX];

	if (s->topic == NULL) {
		zend_throw_error(NULL, "RatchetRelay\\Messaging\\Subscription is not open");
		return NULL;
	}

	if (s->closed || s->ended) {
		ratchet_throw_subscription_ended(s->closed ? RRC_SRV_NONE : s->end_code,
		                                 sub_what(s, what, sizeof(what)));
		return NULL;
	}

	return s;
}

/* The server ended the subscription for good: every later call throws. */
static void sub_end(ratchet_subscription_t *s, int code)
{
	s->ended = true;
	s->end_code = code;
	sub_drop(s);
}

/* Codes after which the same subscribe can never succeed: the library's ends_for_good. */
static bool code_ends(int code)
{
	return code == RRC_SRV_TOPIC_DELETED || code == RRC_SRV_UNKNOWN_TOPIC ||
	       code == RRC_SRV_DENIED || code == RRC_SRV_CURSOR_BEHIND_RETENTION ||
	       code == RRC_SRV_BAD_REQUEST;
}

/* Codes of a node that cannot open the subscription now: another node, or a later try, may. */
static bool code_later(int code)
{
	return code == RRC_SRV_NO_LEADER || code == RRC_SRV_BUSY || code == RRC_SRV_STOPPING ||
	       code == RRC_SRV_NOT_ACCEPTING;
}

/* The next open starts at the node after the one the consumer is on: it stops. */
static void sub_move_on(ratchet_subscription_t *s)
{
	ratchet_dial_t *d = &s->dial;
	uint32_t next = d->first_node + 1;

	if (s->consumer != NULL && s->pid == getpid()) {
		const char *host = rrc_consumer_peer_host(s->consumer);
		uint16_t port = rrc_consumer_peer_port(s->consumer);

		for (uint32_t i = 0; i < d->node_count; i++) {
			if (d->nodes[i].port == port && strcmp(ZSTR_VAL(d->nodes[i].host), host) == 0) {
				next = i + 1;
				break;
			}
		}
	}

	d->first_node = next % d->node_count;
}

/*
 * Open a consumer on one node. *server_error is the code of a refusal, of the hello (STOPPING,
 * NOT_ACCEPTING) or of the subscribe.
 */
static rrc_status_t sub_open_node(ratchet_subscription_t *s, uint32_t i, int *server_error)
{
	const ratchet_dial_t *d = &s->dial;
	rrc_options_t opts = {0};

	opts.host = ZSTR_VAL(d->nodes[i].host);
	opts.port = d->nodes[i].port;
	opts.cert_file = ZSTR_VAL(d->cert_file);
	opts.key_file = ZSTR_VAL(d->key_file);
	opts.ca_file = ZSTR_VAL(d->ca_file);
	opts.server_id = ZSTR_VAL(d->server_id);
	opts.timeout_ms = d->timeout_ms;
	opts.max_redirects = d->max_redirects;

	*server_error = RRC_SRV_NONE;

	return rrc_consumer_open(&opts, ZSTR_VAL(s->topic), ZSTR_VAL(s->name), &s->copts,
	                         &s->consumer, server_error);
}

/* What one pass over the nodes came to. */
typedef enum {
	PASS_OPEN,        /* a consumer is open */
	PASS_LATER,       /* each node that answered cannot open it now: NoLeader, Busy, Stopping */
	PASS_UNREACHABLE, /* no node answered */
	PASS_FAILED,      /* a failure that another pass does not mend */
} sub_pass_t;

/*
 * Try each node once, from first_node on. *rc and *code are the status and the server code of the
 * last failure: of a refusal when there was one.
 */
static sub_pass_t sub_pass(ratchet_subscription_t *s, rrc_status_t *rc_out, int *code_out)
{
	ratchet_dial_t *d = &s->dial;
	sub_pass_t result = PASS_UNREACHABLE;

	*rc_out = RRC_ERR_IO;
	*code_out = RRC_SRV_NONE;

	for (uint32_t k = 0; k < d->node_count; k++) {
		uint32_t i = (d->first_node + k) % d->node_count;
		int code = RRC_SRV_NONE;

		s->consumer = NULL;

		rrc_status_t rc = sub_open_node(s, i, &code);

		if (rc == RRC_OK) {
			d->first_node = i;
			s->pid = getpid();
			s->opens++;
			s->reconnects = 0;
			s->opened_at = zend_hrtime();
			s->active = false;
			/* Only the first open starts where the options say: a reopen never skips. */
			s->copts.start = RRC_START_RESUME;
			return PASS_OPEN;
		}

		s->consumer = NULL;

		if (rc == RRC_ERR_SERVER) {
			*rc_out = rc;
			*code_out = code;

			if (!code_later(code)) {
				return PASS_FAILED;
			}

			result = PASS_LATER;
			continue;
		}

		/* The other nodes would give the same answer. */
		if (rc == RRC_ERR_TLS || rc == RRC_ERR_IDENTITY || rc == RRC_ERR_ARG ||
		    rc == RRC_ERR_NOMEM) {
			*rc_out = rc;
			*code_out = RRC_SRV_NONE;
			return PASS_FAILED;
		}

		/* IO, TIMEOUT, PROTOCOL, REDIRECTS: the next node. A refusal says more. */
		if (result == PASS_UNREACHABLE) {
			*rc_out = rc;
		}
	}

	return result;
}

/*
 * Run what waits for the VM between two calls of the library: the time limit, and the handlers
 * of pcntl signals (pcntl_async_signals). True when a handler ran: it may have thrown, or closed
 * the subscription.
 */
static bool sub_interrupt(zend_execute_data *execute_data)
{
	if (!zend_atomic_bool_load_ex(&EG(vm_interrupt))) {
		return false;
	}

	zend_atomic_bool_store_ex(&EG(vm_interrupt), false);

	if (zend_atomic_bool_load_ex(&EG(timed_out))) {
		zend_timeout();
	}

	if (zend_interrupt_function != NULL) {
		zend_interrupt_function(execute_data);
		return true;
	}

	return false;
}

/* Sleep for up to ms, and no later than end (0: no end). */
static void sub_pause(uint32_t ms, zend_hrtime_t end)
{
	if (end != 0) {
		zend_hrtime_t now = zend_hrtime();

		if (now >= end) {
			return;
		}

		zend_hrtime_t left = (end - now) / NS_PER_MS + 1;

		if (left < ms) {
			ms = (uint32_t) left;
		}
	}

	usleep(ms * 1000u);
}

/*
 * Open the consumer: passes over the nodes, with a pause between them, until one opens it or a
 * deadline passes. A pass where nodes refused for now ends at deadline, 0 for none. A pass that
 * reached no node ends at the earlier of deadline and unreachable_end. With execute_data, signal
 * handlers run in the pauses, and *interrupted is set when one ran: the open stops there.
 */
static sub_pass_t sub_open(ratchet_subscription_t *s, zend_hrtime_t deadline,
                           zend_hrtime_t unreachable_end, zend_execute_data *execute_data,
                           bool *interrupted, rrc_status_t *rc, int *code)
{
	uint32_t pause = PAUSE_FIRST_MS;

	for (;;) {
		sub_pass_t pass = sub_pass(s, rc, code);

		if (pass == PASS_OPEN || pass == PASS_FAILED) {
			return pass;
		}

		zend_hrtime_t end = deadline;

		if (pass == PASS_UNREACHABLE && (end == 0 || unreachable_end < end)) {
			end = unreachable_end;
		}

		if (end != 0 && zend_hrtime() >= end) {
			return pass;
		}

		sub_pause(pause, end);
		pause = pause * 2 < PAUSE_MAX_MS ? pause * 2 : PAUSE_MAX_MS;

		if (execute_data != NULL && sub_interrupt(execute_data)) {
			*interrupted = true;
			return pass;
		}
	}
}

/*
 * Throw for an open that did not succeed. ended: the subscription exists, and a refusal that can
 * never succeed ends it.
 */
static void sub_throw_open(ratchet_subscription_t *s, sub_pass_t pass, rrc_status_t rc, int code,
                           bool ended)
{
	char what[WHAT_MAX];

	sub_what(s, what, sizeof(what));

	if (ended && pass == PASS_FAILED && rc == RRC_ERR_SERVER && code_ends(code)) {
		sub_end(s, code);
		ratchet_throw_subscription_ended(code, what);
		return;
	}

	if (rc == RRC_ERR_ARG) {
		zend_value_error("%s: the topic or the subscription name is not valid", what);
		return;
	}

	ratchet_throw_status(rc, code, NULL, what);
}

bool ratchet_subscription_open(zval *rv, const ratchet_dial_t *dial, zend_string *topic,
                               zend_string *name, zval *options)
{
	if (ZSTR_LEN(topic) == 0 || ZSTR_LEN(topic) > RRC_TOPIC_NAME_MAX) {
		zend_argument_value_error(1, "must have 1 to %u bytes", (unsigned) RRC_TOPIC_NAME_MAX);
		return false;
	}

	if (ZSTR_LEN(name) == 0 || ZSTR_LEN(name) > RRC_SUB_NAME_MAX) {
		zend_argument_value_error(2, "must have 1 to %u bytes", (unsigned) RRC_SUB_NAME_MAX);
		return false;
	}

	rrc_consumer_options_t copts = {0};

	if (options != NULL && !subscribe_options_read(options, &copts)) {
		return false;
	}

	object_init_ex(rv, ratchet_ce_subscription);

	ratchet_subscription_t *s = subscription_from(Z_OBJ_P(rv));
	ratchet_dial_t *d = &s->dial;

	s->topic = zend_string_copy(topic);
	s->name = zend_string_copy(name);
	s->copts = copts;
	*d = *dial;
	d->nodes = ecalloc(dial->node_count, sizeof(ratchet_node_t));

	for (uint32_t i = 0; i < dial->node_count; i++) {
		d->nodes[i].host = zend_string_copy(dial->nodes[i].host);
		d->nodes[i].port = dial->nodes[i].port;
	}

	d->cert_file = zend_string_copy(dial->cert_file);
	d->key_file = zend_string_copy(dial->key_file);
	d->ca_file = zend_string_copy(dial->ca_file);
	d->server_id = zend_string_copy(dial->server_id);

	/* NoLeader and Busy are tried again for the timeout of the client, as in the Java SDK. */
	zend_hrtime_t end = zend_hrtime() + (zend_hrtime_t) d->timeout_ms * NS_PER_MS;
	rrc_status_t rc = RRC_OK;
	int code = RRC_SRV_NONE;
	sub_pass_t pass = sub_open(s, end, end, NULL, NULL, &rc, &code);

	if (pass != PASS_OPEN) {
		sub_throw_open(s, pass, rc, code, false);
		zval_ptr_dtor(rv);
		ZVAL_UNDEF(rv);
		return false;
	}

	return true;
}

/* Batch */

typedef struct ratchet_batch {
	zval messages;             /* the IncomingMessage objects, in sequence order */
	zend_object *subscription; /* a reference: the ack goes through it */
	uint32_t open;             /* the open of the subscription that the batch came from */
	rrc_batch_t batch;         /* for the ack; its messages are not kept */
	zend_object std;
} ratchet_batch_t;

static zend_object_handlers batch_handlers;

static ratchet_batch_t *batch_from(zend_object *obj)
{
	return (ratchet_batch_t *) ((char *) obj - offsetof(ratchet_batch_t, std));
}

static zend_object *batch_create(zend_class_entry *ce)
{
	ratchet_batch_t *b = zend_object_alloc(sizeof(ratchet_batch_t), ce);

	zend_object_std_init(&b->std, ce);
	object_properties_init(&b->std, ce);
	b->std.handlers = &batch_handlers;
	ZVAL_EMPTY_ARRAY(&b->messages);

	return &b->std;
}

static void batch_free(zend_object *obj)
{
	ratchet_batch_t *b = batch_from(obj);

	zval_ptr_dtor(&b->messages);

	if (b->subscription != NULL) {
		OBJ_RELEASE(b->subscription);
	}

	zend_object_std_dtor(obj);
}

static HashTable *batch_debug_info(zend_object *obj, int *is_temp)
{
	ratchet_batch_t *b = batch_from(obj);
	HashTable *ht = zend_new_array(1);

	*is_temp = 1;
	Z_TRY_ADDREF(b->messages);
	zend_hash_str_update(ht, ZEND_STRL("messages"), &b->messages);

	return ht;
}

/* A Batch with copies of the messages of the library: they are valid only until its next call. */
static void batch_new(zval *rv, ratchet_subscription_t *s, const rrc_batch_t *in)
{
	object_init_ex(rv, ratchet_ce_batch);

	ratchet_batch_t *b = batch_from(Z_OBJ_P(rv));

	b->batch = *in;
	b->batch.messages = NULL;
	b->open = s->opens;
	b->subscription = &s->std;
	GC_ADDREF(&s->std);

	array_init_size(&b->messages, (uint32_t) in->count);

	for (size_t i = 0; i < in->count; i++) {
		zval d;

		incoming_message_new(&d, &in->messages[i]);
		add_next_index_zval(&b->messages, &d);
	}
}

/*
 * Send the ack of a batch. Quiet when it cannot apply: the batch is from an earlier consumer, the
 * subscription is closed, ended or lost. A failed write drops the consumer, and the next take()
 * opens it again: the messages come again then, as after any failure.
 */
static void batch_ack(ratchet_batch_t *b, uint64_t sequence)
{
	ratchet_subscription_t *s = subscription_from(b->subscription);

	if (s->consumer == NULL || s->pid != getpid() || s->opens != b->open) {
		return;
	}

	rrc_status_t rc = rrc_consumer_ack_to(s->consumer, &b->batch, sequence);

	if (rc == RRC_ERR_ENDED) {
		sub_end(s, rrc_consumer_server_error(s->consumer));
	} else if (rc != RRC_OK) {
		sub_drop(s);
	}
}

ZEND_METHOD(RatchetRelay_Messaging_Batch, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(RatchetRelay_Messaging_Batch, messages)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_COPY(&batch_from(Z_OBJ_P(ZEND_THIS))->messages);
}

ZEND_METHOD(RatchetRelay_Messaging_Batch, ack)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_batch_t *b = batch_from(Z_OBJ_P(ZEND_THIS));

	if (b->subscription != NULL) {
		batch_ack(b, b->batch.last_sequence);
	}
}

ZEND_METHOD(RatchetRelay_Messaging_Batch, ackTo)
{
	zend_long sequence;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(sequence)
	ZEND_PARSE_PARAMETERS_END();

	ratchet_batch_t *b = batch_from(Z_OBJ_P(ZEND_THIS));

	if (b->subscription == NULL) {
		return;
	}

	if (sequence < 1 || (uint64_t) sequence < b->batch.first_sequence ||
	    (uint64_t) sequence > b->batch.last_sequence) {
		zend_argument_value_error(1, "must be from %" PRIu64 " to %" PRIu64
		                             ", the sequences of this batch",
		                          b->batch.first_sequence, b->batch.last_sequence);
		RETURN_THROWS();
	}

	batch_ack(b, (uint64_t) sequence);
}

/* Subscription methods */

ZEND_METHOD(RatchetRelay_Messaging_Subscription, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(RatchetRelay_Messaging_Subscription, take)
{
	zend_long timeout = 0;
	bool timeout_null = true;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(timeout, timeout_null)
	ZEND_PARSE_PARAMETERS_END();

	if (!timeout_null && timeout < 0) {
		zend_argument_value_error(1, "must be 0 or more, or null");
		RETURN_THROWS();
	}

	ratchet_subscription_t *s = sub_usable(Z_OBJ_P(ZEND_THIS));

	if (s == NULL) {
		RETURN_THROWS();
	}

	zend_hrtime_t deadline = 0; /* 0: wait until a batch comes */

	if (!timeout_null && timeout < TIMEOUT_ENDLESS_MS) {
		deadline = zend_hrtime() + (zend_hrtime_t) timeout * NS_PER_MS;
	}

	uint32_t opened_here = 0;
	char what[WHAT_MAX];

	for (;;) {
		if (s->consumer != NULL && s->pid != getpid()) {
			/* After a fork the consumer belongs to the parent. */
			s->consumer = NULL;
		}

		if (s->consumer == NULL) {
			zend_hrtime_t unreachable_end =
			    zend_hrtime() + (zend_hrtime_t) s->dial.timeout_ms * NS_PER_MS;
			bool interrupted = false;
			rrc_status_t rc = RRC_OK;
			int code = RRC_SRV_NONE;
			sub_pass_t pass =
			    sub_open(s, deadline, unreachable_end, execute_data, &interrupted, &rc, &code);

			if (EG(exception)) {
				/* A signal handler threw. */
				sub_drop(s);
				RETURN_THROWS();
			}

			if (pass == PASS_OPEN) {
				opened_here++;
			} else if (interrupted || pass == PASS_LATER) {
				/* The next take() goes on trying. */
				RETURN_NULL();
			} else {
				sub_throw_open(s, pass, rc, code, true);
				RETURN_THROWS();
			}
		}

		uint32_t wait = WAIT_STEP_MS;

		if (deadline != 0) {
			zend_hrtime_t now = zend_hrtime();
			zend_hrtime_t left = now < deadline ? (deadline - now + NS_PER_MS - 1) / NS_PER_MS : 0;

			if (left < wait) {
				wait = (uint32_t) left;
			}
		}

		rrc_batch_t batch;
		rrc_status_t rc = rrc_consumer_next(s->consumer, wait, &batch);
		int reconnects = rrc_consumer_reconnects(s->consumer);

		/*
		 * The library reconnected the consumer by itself, inside this call: on the server it is a
		 * new consumer, as after an open here. Its batches from before ack nothing, and it is not
		 * the active one until it shows it.
		 */
		if (reconnects != s->reconnects) {
			s->reconnects = reconnects;
			s->opens++;
			s->opened_at = zend_hrtime();
			s->active = false;
		}

		if (rc == RRC_OK && batch.count > 0) {
			s->active = true;
			batch_new(return_value, s, &batch);
			return;
		}

		if (rc == RRC_OK) {
			if (sub_interrupt(execute_data)) {
				if (EG(exception)) {
					RETURN_THROWS();
				}

				RETURN_NULL();
			}

			if (deadline != 0 && zend_hrtime() >= deadline) {
				RETURN_NULL();
			}

			continue;
		}

		if (rc == RRC_ERR_ENDED) {
			int code = rrc_consumer_server_error(s->consumer);

			sub_end(s, code);
			ratchet_throw_subscription_ended(code, sub_what(s, what, sizeof(what)));
			RETURN_THROWS();
		}

		/* The connection is lost, or the node stops: open the subscription again. */
		if (rc == RRC_ERR_SERVER && rrc_consumer_server_error(s->consumer) == RRC_SRV_STOPPING) {
			sub_move_on(s);
		}

		sub_drop(s);

		if (rc == RRC_ERR_NOMEM) {
			zend_throw_error(NULL, "%s: out of memory", sub_what(s, what, sizeof(what)));
			RETURN_THROWS();
		}

		if (deadline != 0 && zend_hrtime() >= deadline) {
			RETURN_NULL();
		}

		/* A consumer that fails as soon as it is open is not opened again at full speed. */
		if (opened_here > 0) {
			sub_pause(PAUSE_FIRST_MS * (opened_here < 20 ? opened_here : 20), deadline);

			if (sub_interrupt(execute_data)) {
				if (EG(exception)) {
					RETURN_THROWS();
				}

				RETURN_NULL();
			}
		}
	}
}

ZEND_METHOD(RatchetRelay_Messaging_Subscription, seek)
{
	zval *position;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(position, ratchet_ce_seek_position)
	ZEND_PARSE_PARAMETERS_END();

	ratchet_subscription_t *s = sub_usable(Z_OBJ_P(ZEND_THIS));

	if (s == NULL) {
		RETURN_THROWS();
	}

	const ratchet_seek_position_t *p = seek_position_from(Z_OBJ_P(position));
	zend_hrtime_t end = zend_hrtime() + (zend_hrtime_t) s->dial.timeout_ms * NS_PER_MS;
	uint32_t pause = 5; /* before a seek again after BadRequest or Busy: doubled up to 100 ms */
	char what[WHAT_MAX];

	sub_what(s, what, sizeof(what));

	for (;;) {
		if (s->consumer != NULL && s->pid != getpid()) {
			s->consumer = NULL;
		}

		if (s->consumer == NULL) {
			rrc_status_t rc = RRC_OK;
			int code = RRC_SRV_NONE;
			sub_pass_t pass = sub_open(s, end, end, NULL, NULL, &rc, &code);

			if (pass != PASS_OPEN) {
				sub_throw_open(s, pass, rc, code, true);
				RETURN_THROWS();
			}
		}

		rrc_status_t rc = rrc_consumer_seek(s->consumer, p->kind, p->value, NULL);

		if (rc == RRC_OK) {
			s->active = true;
			return;
		}

		int code = rrc_consumer_server_error(s->consumer);

		/* The consumer may not be the active one yet: see SEEK_SETTLE_MS. */
		if (rc == RRC_ERR_SERVER && code == RRC_SRV_BAD_REQUEST && !s->active) {
			zend_hrtime_t settled = s->opened_at + (zend_hrtime_t) SEEK_SETTLE_MS * NS_PER_MS;

			if (zend_hrtime() < settled) {
				sub_pause(pause, settled);
				pause = pause * 2 < 100 ? pause * 2 : 100;
				continue;
			}
		}

		/*
		 * Busy: the node holds another request that waits for its log entry, for a moment. The
		 * seek sets an absolute place, so it is made again on the same connection, within the
		 * timeout of the client. The Java SDK throws Busy here.
		 */
		if (rc == RRC_ERR_SERVER && code == RRC_SRV_BUSY && zend_hrtime() < end) {
			sub_pause(pause, end);
			pause = pause * 2 < 100 ? pause * 2 : 100;
			continue;
		}

		if (rc == RRC_ERR_ENDED) {
			sub_end(s, code);
			ratchet_throw_subscription_ended(code, what);
			RETURN_THROWS();
		}

		/* A refusal keeps the subscription and its connection: the caller seeks again. */
		if (rc == RRC_ERR_SERVER && code != RRC_SRV_STOPPING) {
			ratchet_throw_status(rc, code, NULL, what);
			RETURN_THROWS();
		}

		if (rc == RRC_ERR_ARG || rc == RRC_ERR_NOMEM) {
			ratchet_throw_status(rc, code, NULL, what);
			RETURN_THROWS();
		}

		/* Lost, or the node stops: the seek sets an absolute place, so it is made again. */
		if (rc == RRC_ERR_SERVER) {
			sub_move_on(s);
		}

		sub_drop(s);

		if (zend_hrtime() >= end) {
			ratchet_throw_status(rc, code, NULL, what);
			RETURN_THROWS();
		}
	}
}

ZEND_METHOD(RatchetRelay_Messaging_Subscription, topic)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_subscription_t *s = subscription_from(Z_OBJ_P(ZEND_THIS));

	RETURN_STR_COPY(s->topic != NULL ? s->topic : ZSTR_EMPTY_ALLOC());
}

ZEND_METHOD(RatchetRelay_Messaging_Subscription, name)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_subscription_t *s = subscription_from(Z_OBJ_P(ZEND_THIS));

	RETURN_STR_COPY(s->name != NULL ? s->name : ZSTR_EMPTY_ALLOC());
}

ZEND_METHOD(RatchetRelay_Messaging_Subscription, close)
{
	ZEND_PARSE_PARAMETERS_NONE();

	ratchet_subscription_t *s = subscription_from(Z_OBJ_P(ZEND_THIS));

	sub_drop(s);
	s->closed = true;
}

void ratchet_consumer_minit(void)
{
	ratchet_ce_subscription->create_object = subscription_create;
	memcpy(&subscription_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	subscription_handlers.offset = offsetof(ratchet_subscription_t, std);
	subscription_handlers.free_obj = subscription_free;
	subscription_handlers.clone_obj = NULL;
	subscription_handlers.get_debug_info = subscription_debug_info;

	ratchet_ce_batch->create_object = batch_create;
	memcpy(&batch_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	batch_handlers.offset = offsetof(ratchet_batch_t, std);
	batch_handlers.free_obj = batch_free;
	batch_handlers.clone_obj = NULL;
	batch_handlers.get_debug_info = batch_debug_info;

	ratchet_ce_incoming_message->create_object = incoming_message_create;
	memcpy(&incoming_message_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	incoming_message_handlers.offset = offsetof(ratchet_incoming_message_t, std);
	incoming_message_handlers.free_obj = incoming_message_free;
	incoming_message_handlers.clone_obj = NULL;
	incoming_message_handlers.get_debug_info = incoming_message_debug_info;

	ratchet_ce_seek_position->create_object = seek_position_create;
	memcpy(&seek_position_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	seek_position_handlers.offset = offsetof(ratchet_seek_position_t, std);
	seek_position_handlers.clone_obj = NULL;
	seek_position_handlers.get_debug_info = seek_position_debug_info;
}
