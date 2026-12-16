/* The value classes: TlsConfig, NodeAddress, ServerLimits, OutgoingMessage and MessageId. */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "Zend/zend_exceptions.h"
#include "Zend/zend_smart_str.h"
#include "ext/hash/php_hash.h"
#include "ext/hash/php_hash_sha.h"
#include "ext/random/php_random.h"
#include "php_ratchet.h"

/* The tag hashed before the parts of MessageId::fromParts(): version 1 of the algorithm. */
#define RATCHET_ID_TAG "ratchet.message-id.v1"

/* TlsConfig */

ZEND_METHOD(RatchetRelay_TlsConfig, __construct)
{
	zend_string *cert, *key, *ca;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR(cert)
		Z_PARAM_PATH_STR(key)
		Z_PARAM_PATH_STR(ca)
	ZEND_PARSE_PARAMETERS_END();

	if (ZSTR_LEN(cert) == 0) {
		zend_argument_value_error(1, "must not be empty");
		RETURN_THROWS();
	}

	if (ZSTR_LEN(key) == 0) {
		zend_argument_value_error(2, "must not be empty");
		RETURN_THROWS();
	}

	if (ZSTR_LEN(ca) == 0) {
		zend_argument_value_error(3, "must not be empty");
		RETURN_THROWS();
	}

	zend_object *this = Z_OBJ_P(ZEND_THIS);

	zend_update_property_str(ratchet_ce_tls_config, this, ZEND_STRL("certFile"), cert);
	zend_update_property_str(ratchet_ce_tls_config, this, ZEND_STRL("keyFile"), key);
	zend_update_property_str(ratchet_ce_tls_config, this, ZEND_STRL("caFile"), ca);
}

/* NodeAddress */

bool ratchet_host_check(const char *host, size_t len, zend_long port, uint32_t arg_num,
                        zend_string **out)
{
	if (len >= 2 && host[0] == '[' && host[len - 1] == ']') {
		host++;
		len -= 2;

		if (memchr(host, ':', len) == NULL) {
			zend_argument_value_error(arg_num, "has brackets, which are for an IPv6 address");
			return false;
		}
	}

	if (len == 0) {
		zend_argument_value_error(arg_num, "must have a host");
		return false;
	}

	if (len > RATCHET_HOST_MAX) {
		zend_argument_value_error(arg_num, "must have a host of at most %u bytes",
		                          (unsigned) RATCHET_HOST_MAX);
		return false;
	}

	for (size_t i = 0; i < len; i++) {
		unsigned char c = (unsigned char) host[i];

		if (c <= ' ' || c == '[' || c == ']' || c == '/' || c >= 0x7F) {
			zend_argument_value_error(arg_num, "has a character that is not allowed in a host");
			return false;
		}
	}

	if (port < 1 || port > 65535) {
		zend_argument_value_error(arg_num, "must have a port from 1 to 65535");
		return false;
	}

	*out = zend_string_init(host, len, 0);

	return true;
}

bool ratchet_host_port_parse(const char *text, size_t len, uint32_t arg_num, zend_string **host,
                             zend_long *port)
{
	const char *digits = NULL;
	size_t host_len = 0;

	if (len > 0 && text[0] == '[') {
		const char *close = zend_memnstr(text, "]:", 2, text + len);

		if (close == NULL) {
			zend_argument_value_error(arg_num, "must be \"[ipv6]:port\" when it starts with \"[\"");
			return false;
		}

		host_len = (size_t) (close - text) + 1;
		digits = close + 2;
	} else {
		const char *colon = zend_memrchr(text, ':', len);

		if (colon == NULL) {
			zend_argument_value_error(arg_num, "must be \"host:port\"");
			return false;
		}

		host_len = (size_t) (colon - text);

		if (memchr(text, ':', host_len) != NULL) {
			zend_argument_value_error(arg_num,
			                          "must have an IPv6 address in brackets: \"[ipv6]:port\"");
			return false;
		}

		digits = colon + 1;
	}

	size_t digit_count = (size_t) (text + len - digits);
	zend_long value = 0;

	if (digit_count == 0 || digit_count > 5) {
		zend_argument_value_error(arg_num, "must have a port from 1 to 65535");
		return false;
	}

	for (size_t i = 0; i < digit_count; i++) {
		if (digits[i] < '0' || digits[i] > '9') {
			zend_argument_value_error(arg_num, "must have a port from 1 to 65535");
			return false;
		}

		value = value * 10 + (digits[i] - '0');
	}

	if (!ratchet_host_check(text, host_len, value, arg_num, host)) {
		return false;
	}

	*port = value;
	return true;
}

static void node_address_set(zend_object *obj, zend_string *host, zend_long port)
{
	zend_update_property_str(ratchet_ce_node_address, obj, ZEND_STRL("host"), host);
	zend_update_property_long(ratchet_ce_node_address, obj, ZEND_STRL("port"), port);
}

ZEND_METHOD(RatchetRelay_NodeAddress, __construct)
{
	zend_string *host, *clean = NULL;
	zend_long port;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(host)
		Z_PARAM_LONG(port)
	ZEND_PARSE_PARAMETERS_END();

	if (port < 1 || port > 65535) {
		zend_argument_value_error(2, "must be from 1 to 65535");
		RETURN_THROWS();
	}

	if (!ratchet_host_check(ZSTR_VAL(host), ZSTR_LEN(host), port, 1, &clean)) {
		RETURN_THROWS();
	}

	node_address_set(Z_OBJ_P(ZEND_THIS), clean, port);
	zend_string_release(clean);
}

ZEND_METHOD(RatchetRelay_NodeAddress, parse)
{
	zend_string *text, *host = NULL;
	zend_long port = 0;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();

	if (!ratchet_host_port_parse(ZSTR_VAL(text), ZSTR_LEN(text), 1, &host, &port)) {
		RETURN_THROWS();
	}

	object_init_ex(return_value, ratchet_ce_node_address);
	node_address_set(Z_OBJ_P(return_value), host, port);
	zend_string_release(host);
}

ZEND_METHOD(RatchetRelay_NodeAddress, __toString)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zval rv_host, rv_port;
	zend_object *this = Z_OBJ_P(ZEND_THIS);
	zval *host = zend_read_property(ratchet_ce_node_address, this, ZEND_STRL("host"), 0, &rv_host);
	zval *port = zend_read_property(ratchet_ce_node_address, this, ZEND_STRL("port"), 0, &rv_port);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	if (memchr(Z_STRVAL_P(host), ':', Z_STRLEN_P(host)) != NULL) {
		RETURN_NEW_STR(zend_strpprintf(0, "[%s]:" ZEND_LONG_FMT, Z_STRVAL_P(host), Z_LVAL_P(port)));
	}

	RETURN_NEW_STR(zend_strpprintf(0, "%s:" ZEND_LONG_FMT, Z_STRVAL_P(host), Z_LVAL_P(port)));
}

/* ServerLimits */

bool ratchet_node_address_read(zval *address, zend_string **host, zend_long *port)
{
	zval rv_host, rv_port;
	zval *zh = zend_read_property(ratchet_ce_node_address, Z_OBJ_P(address), ZEND_STRL("host"), 0,
	                              &rv_host);
	zval *zp = zend_read_property(ratchet_ce_node_address, Z_OBJ_P(address), ZEND_STRL("port"), 0,
	                              &rv_port);

	if (EG(exception) || Z_TYPE_P(zh) != IS_STRING || Z_TYPE_P(zp) != IS_LONG) {
		return false;
	}

	*host = Z_STR_P(zh);
	*port = Z_LVAL_P(zp);
	return true;
}

void ratchet_node_address_new(zval *rv, const char *host, uint16_t port)
{
	object_init_ex(rv, ratchet_ce_node_address);
	zend_update_property_string(ratchet_ce_node_address, Z_OBJ_P(rv), ZEND_STRL("host"), host);
	zend_update_property_long(ratchet_ce_node_address, Z_OBJ_P(rv), ZEND_STRL("port"), port);
}

bool ratchet_tls_files(zval *tls, zend_string **cert, zend_string **key, zend_string **ca)
{
	static const char *const names[] = {"certFile", "keyFile", "caFile"};
	zend_string **out[] = {cert, key, ca};

	for (int i = 0; i < 3; i++) {
		zval rv;
		zval *zv = zend_read_property(ratchet_ce_tls_config, Z_OBJ_P(tls), names[i],
		                              strlen(names[i]), 0, &rv);

		if (EG(exception) || Z_TYPE_P(zv) != IS_STRING) {
			return false;
		}

		*out[i] = Z_STR_P(zv);
	}

	return true;
}

void ratchet_property_read(INTERNAL_FUNCTION_PARAMETERS, const char *name, size_t len)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zval rv;
	zval *zv = zend_read_property(Z_OBJCE_P(ZEND_THIS), Z_OBJ_P(ZEND_THIS), name, len, 0, &rv);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	RETURN_COPY_DEREF(zv);
}

void ratchet_value_construct(INTERNAL_FUNCTION_PARAMETERS)
{
	zval *args = NULL;
	uint32_t argc = 0;

	ZEND_PARSE_PARAMETERS_START(0, -1)
		Z_PARAM_VARIADIC('*', args, argc)
	ZEND_PARSE_PARAMETERS_END();

	/* The value classes are final, so this is the class that declares the properties. */
	zend_class_entry *ce = Z_OBJCE_P(ZEND_THIS);
	uint32_t want = zend_hash_num_elements(&ce->properties_info);
	uint32_t required = EX(func)->common.required_num_args;
	zend_string *name;
	uint32_t i = 0;

	if (argc < required || argc > want) {
		zend_wrong_parameters_count_error(required, want);
		RETURN_THROWS();
	}

	ZEND_HASH_FOREACH_STR_KEY(&ce->properties_info, name) {
		zval value;

		/* An argument left out takes the default that the stub gives it. */
		if (i < argc) {
			ZVAL_COPY(&value, &args[i]);
		} else if (zend_get_default_from_internal_arg_info(
		               &value, &EX(func)->internal_function.arg_info[i]) != SUCCESS) {
			zend_throw_error(NULL, "%s::__construct(): argument #%u has no default",
			                 ZSTR_VAL(ce->name), i + 1);
			RETURN_THROWS();
		}

		i++;
		zend_update_property_ex(ce, Z_OBJ_P(ZEND_THIS), name, &value);
		zval_ptr_dtor(&value);

		if (EG(exception)) {
			RETURN_THROWS();
		}
	} ZEND_HASH_FOREACH_END();
}

ZEND_METHOD(RatchetRelay_ServerLimits, __construct)
{
	ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

void ratchet_server_limits_new(zval *rv, const rrc_server_info_t *info)
{
	zend_class_entry *ce = ratchet_ce_server_limits;

	object_init_ex(rv, ce);

	zend_object *obj = Z_OBJ_P(rv);

	zend_update_property_long(ce, obj, ZEND_STRL("maxMessageBytes"), info->max_message_bytes);
	zend_update_property_long(ce, obj, ZEND_STRL("maxFrameBytes"), info->max_frame_bytes);
	zend_update_property_long(ce, obj, ZEND_STRL("transactionMaxBytes"), info->txn_max_bytes);
	zend_update_property_long(ce, obj, ZEND_STRL("transactionMaxMessages"),
	                          info->txn_max_messages);
	zend_update_property_long(ce, obj, ZEND_STRL("transactionTimeoutMs"), info->txn_timeout_ms);
	zend_update_property_long(ce, obj, ZEND_STRL("maxInFlight"), info->max_in_flight);
}

/* Headers: the rules of librr_client and the server for a header to publish. */
static bool header_name_valid(const zend_string *name)
{
	size_t len = ZSTR_LEN(name);
	const char *p = ZSTR_VAL(name);

	if (len == 0 || len > RRC_HEADER_NAME_MAX) {
		return false;
	}

	for (size_t i = 0; i < len; i++) {
		char ch = p[i];

		if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') ||
		      ch == '.' || ch == '_' || ch == '-')) {
			return false;
		}
	}

	return true;
}

static bool header_name_is_brokers(const zend_string *name)
{
	size_t prefix = sizeof(RRC_HEADER_BROKER_PREFIX) - 1;

	return ZSTR_LEN(name) >= prefix &&
	       zend_binary_strncasecmp(ZSTR_VAL(name), prefix, RRC_HEADER_BROKER_PREFIX, prefix,
	                               prefix) == 0;
}

/*
 * Header names compare without case, as the server compares them: ASCII only, never by the
 * locale. A name of digits alone is an int key of the array.
 */
static bool header_key_equals(const zend_string *key, zend_ulong index, const char *name,
                              size_t len)
{
	if (key != NULL) {
		return zend_binary_strcasecmp(ZSTR_VAL(key), ZSTR_LEN(key), name, len) == 0;
	}

	char digits[MAX_LENGTH_OF_LONG + 1];
	int n = snprintf(digits, sizeof(digits), ZEND_LONG_FMT, (zend_long) index);

	return (size_t) n == len && memcmp(digits, name, len) == 0;
}

/*
 * The first header whose name equals this one in any case, NULL when there is none. *key gets
 * the name it was stored under when key is not NULL: NULL for an int key.
 */
static zval *header_lookup(HashTable *headers, const char *name, size_t len, zend_string **key)
{
	zend_ulong i;
	zend_string *k;
	zval *v;

	ZEND_HASH_FOREACH_KEY_VAL(headers, i, k, v) {
		if (header_key_equals(k, i, name, len)) {
			if (key != NULL) {
				*key = k;
			}

			ZVAL_DEREF(v);
			return v;
		}
	} ZEND_HASH_FOREACH_END();

	return NULL;
}

/* Headers of a received message: IncomingMessage and SampledMessage. */

void ratchet_header_add(HashTable *headers, const rrc_header_t *h)
{
	zval zv;

	if (header_lookup(headers, h->name, h->name_len, NULL) != NULL) {
		return;
	}

	ZVAL_STRINGL_FAST(&zv, h->value_len != 0 ? (const char *) h->value : "", h->value_len);
	zend_symtable_str_update(headers, h->name, h->name_len, &zv);
}

zval *ratchet_header_find(HashTable *headers, zend_string *name)
{
	return header_lookup(headers, ZSTR_VAL(name), ZSTR_LEN(name), NULL);
}

/* OutgoingMessage */

ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, __construct)
{
	zval *id;
	zend_string *value;
	HashTable *headers = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 3)
		Z_PARAM_OBJECT_OF_CLASS(id, ratchet_ce_message_id)
		Z_PARAM_STR(value)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT(headers)
	ZEND_PARSE_PARAMETERS_END();

	zval list;

	if (headers == NULL || zend_hash_num_elements(headers) == 0) {
		ZVAL_EMPTY_ARRAY(&list);
	} else {
		if (zend_hash_num_elements(headers) > RRC_HEADERS_MAX) {
			zend_argument_value_error(3, "must have at most %u headers",
			                          (unsigned) RRC_HEADERS_MAX);
			RETURN_THROWS();
		}

		/* A copy without references, so a change to the caller's array does not reach it. */
		array_init_size(&list, zend_hash_num_elements(headers));

		zend_ulong index;
		zend_string *key;
		zval *v;

		ZEND_HASH_FOREACH_KEY_VAL(headers, index, key, v) {
			zend_string *name = key != NULL ? zend_string_copy(key) : zend_long_to_str((zend_long) index);
			zend_string *seen_key;

			ZVAL_DEREF(v);

			if (!header_name_valid(name)) {
				zend_argument_value_error(3, "must have names of 1 to %u bytes of letters, digits, "
				                             "'.', '_' and '-', \"%s\" given",
				                          (unsigned) RRC_HEADER_NAME_MAX, ZSTR_VAL(name));
			} else if (header_name_is_brokers(name)) {
				zend_argument_value_error(3, "must not have names that start with \"%s\" in any "
				                             "case, \"%s\" given: those names are the broker's",
				                          RRC_HEADER_BROKER_PREFIX, ZSTR_VAL(name));
			} else if (Z_TYPE_P(v) != IS_STRING) {
				zend_argument_type_error(3, "must have string values, %s given for \"%s\"",
				                         zend_zval_value_name(v), ZSTR_VAL(name));
			} else if (Z_STRLEN_P(v) > RRC_HEADER_VALUE_MAX) {
				zend_argument_value_error(3, "must have values of at most %u bytes, \"%s\" has %zu",
				                          (unsigned) RRC_HEADER_VALUE_MAX, ZSTR_VAL(name),
				                          Z_STRLEN_P(v));
			} else if (header_lookup(Z_ARRVAL(list), ZSTR_VAL(name), ZSTR_LEN(name), &seen_key) !=
			           NULL) {
				/* A PHP array holds a name once, so a repeat differs in case: a string key. */
				zend_argument_value_error(3, "must not repeat a name in any case, \"%s\" repeats "
				                             "\"%s\"",
				                          ZSTR_VAL(name),
				                          seen_key != NULL ? ZSTR_VAL(seen_key) : ZSTR_VAL(name));
			}

			zend_string_release(name);

			if (EG(exception)) {
				zval_ptr_dtor(&list);
				RETURN_THROWS();
			}

			Z_ADDREF_P(v);

			if (key != NULL) {
				zend_hash_add_new(Z_ARRVAL(list), key, v);
			} else {
				zend_hash_index_add_new(Z_ARRVAL(list), index, v);
			}
		} ZEND_HASH_FOREACH_END();
	}

	zend_object *this = Z_OBJ_P(ZEND_THIS);

	zend_update_property(ratchet_ce_outgoing_message, this, ZEND_STRL("id"), id);
	zend_update_property_str(ratchet_ce_outgoing_message, this, ZEND_STRL("value"), value);
	zend_update_property(ratchet_ce_outgoing_message, this, ZEND_STRL("headers"), &list);
	zval_ptr_dtor(&list);
}

/* MessageId: an object with its 16 bytes in the struct, so no code can change them. */

typedef struct ratchet_message_id {
	uint8_t bytes[RRC_ID_BYTES];
	zend_object std;
} ratchet_message_id_t;

static zend_object_handlers message_id_handlers;

static ratchet_message_id_t *message_id_from(zend_object *obj)
{
	return (ratchet_message_id_t *) ((char *) obj - offsetof(ratchet_message_id_t, std));
}

const uint8_t *ratchet_message_id_bytes(zend_object *obj)
{
	return message_id_from(obj)->bytes;
}

static zend_object *message_id_create(zend_class_entry *ce)
{
	ratchet_message_id_t *id = zend_object_alloc(sizeof(ratchet_message_id_t), ce);

	zend_object_std_init(&id->std, ce);
	object_properties_init(&id->std, ce);
	id->std.handlers = &message_id_handlers;

	return &id->std;
}

void ratchet_message_id_new(zval *rv, const uint8_t *bytes)
{
	object_init_ex(rv, ratchet_ce_message_id);
	memcpy(message_id_from(Z_OBJ_P(rv))->bytes, bytes, RRC_ID_BYTES);
}

static bool id_is_zero(const uint8_t *bytes)
{
	uint8_t any = 0;

	for (size_t i = 0; i < RRC_ID_BYTES; i++) {
		any |= bytes[i];
	}

	return any == 0;
}

/* Two ids compare by their bytes, so == works. */
static int message_id_compare(zval *a, zval *b)
{
	ZEND_COMPARE_OBJECTS_FALLBACK(a, b);

	if (Z_OBJCE_P(a) != ratchet_ce_message_id || Z_OBJCE_P(b) != ratchet_ce_message_id) {
		return ZEND_UNCOMPARABLE;
	}

	int c = memcmp(message_id_from(Z_OBJ_P(a))->bytes, message_id_from(Z_OBJ_P(b))->bytes,
	               RRC_ID_BYTES);

	return c < 0 ? -1 : (c > 0 ? 1 : 0);
}

static zend_string *message_id_text(const uint8_t *b)
{
	return zend_strpprintf(
	    0, "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x", b[0], b[1],
	    b[2], b[3], b[4], b[5], b[6], b[7], b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
}

/* var_dump() and print_r() show the id as text. */
static HashTable *message_id_debug_info(zend_object *obj, int *is_temp)
{
	HashTable *ht = zend_new_array(1);
	zval text;

	ZVAL_NEW_STR(&text, message_id_text(message_id_from(obj)->bytes));
	zend_hash_str_add_new(ht, ZEND_STRL("uuid"), &text);
	*is_temp = 1;

	return ht;
}

void ratchet_message_id_minit(void)
{
	ratchet_ce_message_id->create_object = message_id_create;

	memcpy(&message_id_handlers, &std_object_handlers, sizeof(zend_object_handlers));
	message_id_handlers.offset = offsetof(ratchet_message_id_t, std);
	message_id_handlers.clone_obj = NULL; /* an id never changes: a copy has no use */
	message_id_handlers.compare = message_id_compare;
	message_id_handlers.get_debug_info = message_id_debug_info;
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, random)
{
	uint8_t bytes[RRC_ID_BYTES];

	ZEND_PARSE_PARAMETERS_NONE();

	if (php_random_bytes_throw(bytes, sizeof(bytes)) == FAILURE) {
		RETURN_THROWS();
	}

	/* A UUID version 4, so the id is never all zeros. */
	bytes[6] = (uint8_t) ((bytes[6] & 0x0F) | 0x40);
	bytes[8] = (uint8_t) ((bytes[8] & 0x3F) | 0x80);

	ratchet_message_id_new(return_value, bytes);
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromParts)
{
	zval *args;
	uint32_t argc;

	ZEND_PARSE_PARAMETERS_START(1, -1)
		Z_PARAM_VARIADIC('+', args, argc)
	ZEND_PARSE_PARAMETERS_END();

	PHP_SHA256_CTX ctx;
	unsigned char digest[32];

	PHP_SHA256Init(&ctx);
	PHP_SHA256Update(&ctx, (const unsigned char *) RATCHET_ID_TAG, sizeof(RATCHET_ID_TAG) - 1);

	for (uint32_t i = 0; i < argc; i++) {
		zend_string *part = NULL;

		if (!zend_parse_arg_str(&args[i], &part, false, i + 1)) {
			zend_argument_type_error(i + 1, "must be of type string, %s given",
			                         zend_zval_value_name(&args[i]));
			RETURN_THROWS();
		}

		if (ZSTR_LEN(part) > UINT32_MAX) {
			zend_argument_value_error(i + 1, "must be shorter than 4 GiB");
			RETURN_THROWS();
		}

		uint32_t n = (uint32_t) ZSTR_LEN(part);
		unsigned char length[4] = {(unsigned char) n, (unsigned char) (n >> 8),
		                           (unsigned char) (n >> 16), (unsigned char) (n >> 24)};

		PHP_SHA256Update(&ctx, length, sizeof(length));
		PHP_SHA256Update(&ctx, (const unsigned char *) ZSTR_VAL(part), ZSTR_LEN(part));
	}

	PHP_SHA256Final(digest, &ctx);

	/* A UUID version 8 (RFC 9562). */
	digest[6] = (unsigned char) ((digest[6] & 0x0F) | 0x80);
	digest[8] = (unsigned char) ((digest[8] & 0x3F) | 0x80);

	ratchet_message_id_new(return_value, digest);
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromBytes)
{
	zend_string *bytes;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(bytes)
	ZEND_PARSE_PARAMETERS_END();

	if (ZSTR_LEN(bytes) != RRC_ID_BYTES) {
		zend_argument_value_error(1, "must have 16 bytes, not %zu", ZSTR_LEN(bytes));
		RETURN_THROWS();
	}

	if (id_is_zero((const uint8_t *) ZSTR_VAL(bytes))) {
		zend_argument_value_error(1, "must not be all zeros");
		RETURN_THROWS();
	}

	ratchet_message_id_new(return_value, (const uint8_t *) ZSTR_VAL(bytes));
}

static int hex_value(char c)
{
	if (c >= '0' && c <= '9') {
		return c - '0';
	}

	if (c >= 'a' && c <= 'f') {
		return c - 'a' + 10;
	}

	if (c >= 'A' && c <= 'F') {
		return c - 'A' + 10;
	}

	return -1;
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromUuid)
{
	zend_string *uuid;
	uint8_t bytes[RRC_ID_BYTES];

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(uuid)
	ZEND_PARSE_PARAMETERS_END();

	const char *s = ZSTR_VAL(uuid);
	bool ok = ZSTR_LEN(uuid) == 36;
	size_t at = 0;

	for (size_t i = 0; ok && i < 36; i++) {
		if (i == 8 || i == 13 || i == 18 || i == 23) {
			ok = s[i] == '-';
			continue;
		}

		int hi = hex_value(s[i]);
		int lo = hex_value(s[i + 1]);

		if (hi < 0 || lo < 0) {
			ok = false;
			break;
		}

		bytes[at++] = (uint8_t) ((hi << 4) | lo);
		i++;
	}

	if (!ok) {
		zend_argument_value_error(1, "must be a UUID in text form, 36 characters");
		RETURN_THROWS();
	}

	if (id_is_zero(bytes)) {
		zend_argument_value_error(1, "must not be the nil UUID");
		RETURN_THROWS();
	}

	ratchet_message_id_new(return_value, bytes);
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, toBytes)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_STRINGL((const char *) message_id_from(Z_OBJ_P(ZEND_THIS))->bytes, RRC_ID_BYTES);
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, toUuid)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_NEW_STR(message_id_text(message_id_from(Z_OBJ_P(ZEND_THIS))->bytes));
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, __toString)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_NEW_STR(message_id_text(message_id_from(Z_OBJ_P(ZEND_THIS))->bytes));
}

ZEND_METHOD(RatchetRelay_Messaging_MessageId, equals)
{
	zval *other;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(other, ratchet_ce_message_id)
	ZEND_PARSE_PARAMETERS_END();

	RETURN_BOOL(memcmp(message_id_from(Z_OBJ_P(ZEND_THIS))->bytes,
	                   message_id_from(Z_OBJ_P(other))->bytes, RRC_ID_BYTES) == 0);
}

/* The values of the protobuf schemas: a build without librr_protobuf has them too. */

ZEND_METHOD(RatchetRelay_Extension_Protobuf_SchemaVersion, __construct)
{
	ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchema, __construct)
{
	ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, __construct)
{
	ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU);
}

/* The accessors: one method per property */

RATCHET_ACCESSOR(RatchetRelay_TlsConfig, certFile, "certFile")
RATCHET_ACCESSOR(RatchetRelay_TlsConfig, keyFile, "keyFile")
RATCHET_ACCESSOR(RatchetRelay_TlsConfig, caFile, "caFile")

RATCHET_ACCESSOR(RatchetRelay_NodeAddress, host, "host")
RATCHET_ACCESSOR(RatchetRelay_NodeAddress, port, "port")

RATCHET_ACCESSOR(RatchetRelay_ServerLimits, maxMessageBytes, "maxMessageBytes")
RATCHET_ACCESSOR(RatchetRelay_ServerLimits, maxFrameBytes, "maxFrameBytes")
RATCHET_ACCESSOR(RatchetRelay_ServerLimits, transactionMaxBytes, "transactionMaxBytes")
RATCHET_ACCESSOR(RatchetRelay_ServerLimits, transactionMaxMessages, "transactionMaxMessages")
RATCHET_ACCESSOR(RatchetRelay_ServerLimits, transactionTimeoutMs, "transactionTimeoutMs")
RATCHET_ACCESSOR(RatchetRelay_ServerLimits, maxInFlight, "maxInFlight")

RATCHET_ACCESSOR(RatchetRelay_Messaging_OutgoingMessage, id, "id")
RATCHET_ACCESSOR(RatchetRelay_Messaging_OutgoingMessage, value, "value")
RATCHET_ACCESSOR(RatchetRelay_Messaging_OutgoingMessage, headers, "headers")

ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, header)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	zval rv;
	zval *headers = zend_read_property(ratchet_ce_outgoing_message, Z_OBJ_P(ZEND_THIS),
	                                   ZEND_STRL("headers"), 0, &rv);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	zval *value = ratchet_header_find(Z_ARRVAL_P(headers), name);

	if (value == NULL) {
		RETURN_NULL();
	}

	RETURN_COPY(value);
}

RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_SchemaVersion, version, "version")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_SchemaVersion, state, "state")

RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_ProtobufSchema, version, "version")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_ProtobufSchema, state, "state")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_ProtobufSchema, rootMessage, "rootMessage")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_ProtobufSchema, files, "files")

RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_MessageViolation, code, "code")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_MessageViolation, field, "field")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_MessageViolation, path, "path")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_MessageViolation, offset, "offset")
RATCHET_ACCESSOR(RatchetRelay_Extension_Protobuf_MessageViolation, text, "text")
