/*
 * The RatchetRelay\Extension\Protobuf classes: the schemas of the rr_protobuf extension on the
 * server, and a schema compiled in this process. The bundle format, the compiler and the
 * validator are those of the extension itself, from librr_protobuf.
 */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "Zend/zend_enum.h"
#include "Zend/zend_exceptions.h"
#include "ext/standard/php_string.h"
#include "main/php_streams.h"
#include "php_ratchet.h"

#include "rr_protobuf_blob.h"
#include "rr_protobuf_compile.h"
#include "rr_protobuf_limits.h"
#include "rr_protobuf_set.h"
#include "rr_protobuf_validate.h"
#include "rr_protobuf_verdict.h"
#include "rr_protobuf_vtable.h"

#define PB_EXT "rr_protobuf"

/* The codes of the ops, as in rr_protobuf_ops.h. */
#define PB_CODE_NO_VERSION 2
#define PB_CODE_CONFLICT 4
#define PB_CODE_NOT_LEADER 7

#define WHAT_MAX (RRC_TOPIC_NAME_MAX + 64)

_Static_assert(RR_PB_VS_ACTIVE == 0 && RR_PB_VS_DEPRECATED == 1 && RR_PB_VS_RETIRED == 2,
               "state_cases is in value order");
_Static_assert(RR_PB_V_MALFORMED == 1 && RR_PB_V_NO_VERSION == 10,
               "violation_cases is in value order");

static const char *const state_cases[] = {"Active", "Deprecated", "Retired"};
static const char *const violation_cases[] = {
    "Malformed", "UnknownField",     "WireType", "UnknownEnum", "Utf8",
    "Range",     "RepeatedSingular", "Oneof",    "Depth",       "NoVersion"};
static const char *const code_texts[] = {
    "",
    "the request did not decode",
    "no such version",
    "refused",
    "another change came first: try again",
    "over a limit of the extension",
    "a failure inside the extension",
    "the node does not lead: try again"};

#define SET_LONG(zv, name, v) \
	zend_update_property_long(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (zend_long) (v))
#define SET_STRINGL(zv, name, s, len) \
	zend_update_property_stringl(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (s), (len))

/* Set a property to a new value that the property then owns. */
static void set_owned(zval *obj, const char *name, size_t len, zval *value)
{
	zend_update_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, value);
	zval_ptr_dtor(value);
}

static void set_case(zval *obj, const char *name, size_t len, zend_class_entry *ce, const char *c)
{
	zval zv;

	ZVAL_OBJ(&zv, zend_enum_get_case_cstr(ce, c));
	zend_update_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, &zv);
}

static uint32_t le32(const uint8_t *p)
{
	return (uint32_t) p[0] | ((uint32_t) p[1] << 8) | ((uint32_t) p[2] << 16) |
	       ((uint32_t) p[3] << 24);
}

static void put32(uint8_t *p, uint32_t v)
{
	p[0] = (uint8_t) v;
	p[1] = (uint8_t) (v >> 8);
	p[2] = (uint8_t) (v >> 16);
	p[3] = (uint8_t) (v >> 24);
}

/*
 * The allocator the library asks for: it only takes, and everything goes at once. The memory is
 * cleared and aligned to 16 bytes.
 */

typedef struct arena_chunk {
	struct arena_chunk *next;
	size_t used;
	size_t cap;
} arena_chunk_t;

typedef struct arena {
	arena_chunk_t *head;
} arena_t;

#define ARENA_ALIGN 16u
#define ARENA_HEAD ((sizeof(arena_chunk_t) + ARENA_ALIGN - 1) & ~(size_t) (ARENA_ALIGN - 1))
#define ARENA_CHUNK (64u * 1024u)

static void *arena_alloc(void *ctx, size_t size)
{
	arena_t *a = ctx;
	arena_chunk_t *c = a->head;

	if (size > SIZE_MAX - 2 * ARENA_ALIGN - ARENA_HEAD) {
		return NULL;
	}

	size = (size + ARENA_ALIGN - 1) & ~(size_t) (ARENA_ALIGN - 1);

	if (c == NULL || c->cap - c->used < size) {
		size_t cap = size > ARENA_CHUNK ? size : ARENA_CHUNK;

		/* Room to move the first byte up to the alignment. */
		c = ecalloc(1, ARENA_HEAD + cap + ARENA_ALIGN);
		c->cap = cap;
		c->next = a->head;
		a->head = c;
	}

	uintptr_t base = ((uintptr_t) c + ARENA_HEAD + ARENA_ALIGN - 1) & ~(uintptr_t) (ARENA_ALIGN - 1);
	void *p = (void *) (base + c->used);

	c->used += size;
	return p;
}

static void arena_free(arena_t *a)
{
	while (a->head != NULL) {
		arena_chunk_t *next = a->head->next;

		efree(a->head);
		a->head = next;
	}
}

/* The files of a schema */

/*
 * Read the files argument: file name to text. The strings are not copied. False with a ValueError
 * for argument arg_num.
 */
static bool files_read(HashTable *files, uint32_t arg_num, rr_pb_source_t *out, uint16_t *count)
{
	uint32_t n = zend_hash_num_elements(files), i = 0;
	zend_string *name;
	zval *text;

	if (n == 0 || n > RR_PB_MAX_BUNDLE_FILES) {
		zend_argument_value_error(arg_num, "must have 1 to %u files",
		                          (unsigned) RR_PB_MAX_BUNDLE_FILES);
		return false;
	}

	ZEND_HASH_FOREACH_STR_KEY_VAL(files, name, text) {
		ZVAL_DEREF(text);

		if (name == NULL) {
			zend_argument_value_error(
			    arg_num, "must map file names to texts: a name that is a number, as \"1\", "
			             "cannot be a key of a PHP array");
			return false;
		}

		if (ZSTR_LEN(name) == 0 || Z_TYPE_P(text) != IS_STRING) {
			zend_argument_value_error(arg_num, "must map file names to texts");
			return false;
		}

		if (ZSTR_LEN(name) > RR_PB_MAX_NAME_BYTES || memchr(ZSTR_VAL(name), '\0', ZSTR_LEN(name))) {
			zend_argument_value_error(arg_num, "has a file name of more than %u bytes, or with "
			                                   "a zero byte",
			                          (unsigned) RR_PB_MAX_NAME_BYTES);
			return false;
		}

		out[i].path.text = ZSTR_VAL(name);
		out[i].path.len = ZSTR_LEN(name);
		out[i].text.text = Z_STRVAL_P(text);
		out[i].text.len = Z_STRLEN_P(text);
		i++;
	} ZEND_HASH_FOREACH_END();

	*count = (uint16_t) n;
	return true;
}

/*
 * Read the files of the paths argument into a new array of base name to text. False with a
 * ValueError for argument arg_num; files is then not set.
 */
static bool paths_read(HashTable *paths, uint32_t arg_num, zval *files)
{
	zval *path;

	array_init(files);

	ZEND_HASH_FOREACH_VAL(paths, path) {
		ZVAL_DEREF(path);

		if (Z_TYPE_P(path) != IS_STRING || Z_STRLEN_P(path) == 0 ||
		    memchr(Z_STRVAL_P(path), '\0', Z_STRLEN_P(path)) != NULL) {
			zend_argument_value_error(arg_num, "must hold paths of files");
			goto fail;
		}

		zend_string *name = php_basename(Z_STRVAL_P(path), Z_STRLEN_P(path), NULL, 0);
		zend_ulong index;

		if (ZSTR_LEN(name) == 0 || ZEND_HANDLE_NUMERIC_STR(ZSTR_VAL(name), ZSTR_LEN(name), index)) {
			zend_argument_value_error(arg_num, "has the path %s, whose file name is empty or a "
			                                   "number",
			                          Z_STRVAL_P(path));
			zend_string_release(name);
			goto fail;
		}

		if (zend_hash_exists(Z_ARRVAL_P(files), name)) {
			zend_argument_value_error(arg_num, "has two files named %s", ZSTR_VAL(name));
			zend_string_release(name);
			goto fail;
		}

		php_stream *stream = php_stream_open_wrapper(Z_STRVAL_P(path), "rb", 0, NULL);
		zend_string *text = stream != NULL ? php_stream_copy_to_mem(stream, PHP_STREAM_COPY_ALL, 0)
		                                   : NULL;

		if (stream != NULL) {
			php_stream_close(stream);
		}

		if (text == NULL || EG(exception)) {
			if (text != NULL) {
				zend_string_release(text);
			}

			if (!EG(exception)) {
				zend_argument_value_error(arg_num, "has the file %s, which cannot be read",
				                          Z_STRVAL_P(path));
			}

			zend_string_release(name);
			goto fail;
		}

		zval zv;

		ZVAL_STR(&zv, text);
		zend_hash_add_new(Z_ARRVAL_P(files), name, &zv);
		zend_string_release(name);
	} ZEND_HASH_FOREACH_END();

	return true;

fail:
	zval_ptr_dtor(files);
	ZVAL_UNDEF(files);
	return false;
}

/* Check a root message name. False with a ValueError. */
static bool root_check(const zend_string *root, uint32_t arg_num)
{
	if (ZSTR_LEN(root) == 0 || ZSTR_LEN(root) > RR_PB_MAX_NAME_BYTES) {
		zend_argument_value_error(arg_num, "must have 1 to %u bytes",
		                          (unsigned) RR_PB_MAX_NAME_BYTES);
		return false;
	}

	return true;
}

/* The schemas on the server */

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

ZEND_METHOD(RatchetRelay_Admin_Extensions, protobuf)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client = ratchet_service_client(ZEND_THIS);

	if (client == NULL) {
		RETURN_THROWS();
	}

	ratchet_service_new(return_value, ratchet_ce_protobuf_schemas, client);
}

static bool topic_check(const zend_string *topic)
{
	if (ZSTR_LEN(topic) == 0 || ZSTR_LEN(topic) > RRC_TOPIC_NAME_MAX) {
		zend_argument_value_error(1, "must have 1 to %u bytes", (unsigned) RRC_TOPIC_NAME_MAX);
		return false;
	}

	return true;
}

static bool version_check(zend_long version, uint32_t arg_num)
{
	if (version < 1 || version > UINT32_MAX) {
		zend_argument_value_error(arg_num, "must be from 1 to %u", UINT32_MAX);
		return false;
	}

	return true;
}

/*
 * Call an op of the extension on a topic. True when the op answered with code 0: *reply is then
 * for rrc_ext_free. With no_version, the code "no such version" also gives true, sets it and
 * leaves no reply. False with an exception.
 */
static bool pb_call(zval *this, const char *op, const zend_string *topic, const void *body,
                    size_t len, uint8_t **reply, size_t *reply_len, bool *no_version)
{
	zend_object *client = ratchet_service_client(this);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	*reply = NULL;
	*reply_len = 0;

	if (conn == NULL) {
		return false;
	}

	char what[WHAT_MAX];
	rrc_ext_result_t result = {0};
	rrc_status_t rc =
	    rrc_ext_call(conn, PB_EXT, op, ZSTR_VAL(topic), body, len, reply, reply_len, &result);

	snprintf(what, sizeof(what), PB_EXT " %s on topic %s", op, ZSTR_VAL(topic));

	if (!ratchet_client_finish(client, rc, what, false)) {
		return false;
	}

	if (result.code == 0) {
		return true;
	}

	rrc_ext_free(*reply);
	*reply = NULL;
	*reply_len = 0;

	if (no_version != NULL && result.code == PB_CODE_NO_VERSION) {
		*no_version = true;
		return true;
	}

	zend_class_entry *ce = ratchet_ce_extension_command_exception;
	const char *text = result.code < sizeof(code_texts) / sizeof(code_texts[0])
	                       ? code_texts[result.code]
	                       : "refused with a code that is not known";
	zend_object *e = zend_throw_exception_ex(ce, 0, "%s: %s (code %u)", what,
	                                         result.text[0] != '\0' ? result.text : text,
	                                         (unsigned) result.code);

	zend_update_property_string(ce, e, ZEND_STRL("extension"), PB_EXT);
	zend_update_property_string(ce, e, ZEND_STRL("op"), op);
	zend_update_property_long(ce, e, ZEND_STRL("commandCode"), result.code);
	zend_update_property_string(ce, e, ZEND_STRL("text"), result.text);
	return false;
}

/* A reply that is not what the op gives. */
static void throw_reply(const char *op, const zend_string *topic)
{
	char what[WHAT_MAX];

	snprintf(what, sizeof(what), PB_EXT " %s on topic %s", op, ZSTR_VAL(topic));
	ratchet_throw_status(RRC_ERR_PROTOCOL, RRC_SRV_NONE, NULL, what);
}

/* Register the files (file name to text) as a new version. */
static void schemas_register(zval *this, zval *return_value, const zend_string *topic,
                             const zend_string *root, HashTable *files)
{
	rr_pb_source_t sources[RR_PB_MAX_BUNDLE_FILES];
	rr_pb_ver_t ver = {0};

	if (!files_read(files, 3, sources, &ver.file_count)) {
		RETURN_THROWS();
	}

	ver.root.text = ZSTR_VAL(root);
	ver.root.len = ZSTR_LEN(root);
	ver.files = sources;

	size_t size = rr_pb_bundle_size(&ver);

	if (size == 0 || size > RRC_EXT_BODY_MAX) {
		zend_argument_value_error(3, "must be a bundle within the limits of the extension: %u "
		                             "files, %u bytes in all",
		                          (unsigned) RR_PB_MAX_BUNDLE_FILES,
		                          (unsigned) RR_PB_MAX_BUNDLE_BYTES);
		RETURN_THROWS();
	}

	uint8_t *body = emalloc(size);
	uint8_t *reply = NULL;
	size_t reply_len = 0;

	if (rr_pb_bundle_encode(&ver, body, size) != size) {
		efree(body);
		zend_argument_value_error(3, "must be a bundle within the limits of the extension");
		RETURN_THROWS();
	}

	bool ok = pb_call(this, "register", topic, body, size, &reply, &reply_len, NULL);

	efree(body);

	if (!ok) {
		RETURN_THROWS();
	}

	if (reply_len != 4) {
		rrc_ext_free(reply);
		throw_reply("register", topic);
		RETURN_THROWS();
	}

	RETVAL_LONG(le32(reply));
	rrc_ext_free(reply);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, register)
{
	zend_string *topic, *root;
	HashTable *files;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_PATH_STR(root)
		Z_PARAM_ARRAY_HT(files)
	ZEND_PARSE_PARAMETERS_END();

	if (!topic_check(topic) || !root_check(root, 2)) {
		RETURN_THROWS();
	}

	schemas_register(ZEND_THIS, return_value, topic, root, files);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, registerFiles)
{
	zend_string *topic, *root;
	HashTable *paths;
	zval files;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_PATH_STR(root)
		Z_PARAM_ARRAY_HT(paths)
	ZEND_PARSE_PARAMETERS_END();

	if (!topic_check(topic) || !root_check(root, 2) || !paths_read(paths, 3, &files)) {
		RETURN_THROWS();
	}

	schemas_register(ZEND_THIS, return_value, topic, root, Z_ARRVAL(files));
	zval_ptr_dtor(&files);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, list)
{
	zend_string *topic;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(topic)
	ZEND_PARSE_PARAMETERS_END();

	if (!topic_check(topic)) {
		RETURN_THROWS();
	}

	uint8_t *reply = NULL;
	size_t reply_len = 0;

	if (!pb_call(ZEND_THIS, "list", topic, NULL, 0, &reply, &reply_len, NULL)) {
		RETURN_THROWS();
	}

	/* u32 count, then per version u32 number, u8 state, 3 zero bytes. */
	uint32_t count = reply_len >= 4 ? le32(reply) : 0;

	if (reply_len < 4 || (reply_len - 4) / 8 != count || (reply_len - 4) % 8 != 0) {
		rrc_ext_free(reply);
		throw_reply("list", topic);
		RETURN_THROWS();
	}

	array_init_size(return_value, count);

	for (uint32_t i = 0; i < count; i++) {
		const uint8_t *row = reply + 4 + (size_t) i * 8;
		zval version;

		if (row[4] > RR_PB_VS_RETIRED) {
			rrc_ext_free(reply);
			zval_ptr_dtor(return_value);
			throw_reply("list", topic);
			RETURN_THROWS();
		}

		object_init_ex(&version, ratchet_ce_schema_version);
		SET_LONG(&version, "version", le32(row));
		set_case(&version, ZEND_STRL("state"), ratchet_ce_schema_state, state_cases[row[4]]);
		add_next_index_zval(return_value, &version);
	}

	rrc_ext_free(reply);
}

/*
 * Show a version (0: the newest that is not retired) into rv, which is null when there is no such
 * version. False with an exception.
 */
static bool schemas_show(zval *this, const zend_string *topic, uint32_t version, zval *rv)
{
	uint8_t body[4], *reply = NULL;
	size_t reply_len = 0;
	bool no_version = false;

	put32(body, version);
	ZVAL_NULL(rv);

	if (!pb_call(this, "show", topic, body, sizeof(body), &reply, &reply_len, &no_version)) {
		return false;
	}

	if (no_version) {
		return true;
	}

	/* u32 number, u8 state, 3 zero bytes, bundle. */
	arena_t arena = {NULL};
	rr_pb_alloc_t alloc = {&arena, arena_alloc};
	rr_pb_ver_t ver = {0};

	if (reply_len < 8 || reply[4] > RR_PB_VS_RETIRED ||
	    rr_pb_bundle_decode(&alloc, reply + 8, reply_len - 8, &ver) != RR_PB_BLOB_OK) {
		arena_free(&arena);
		rrc_ext_free(reply);
		throw_reply("show", topic);
		return false;
	}

	zval files;

	object_init_ex(rv, ratchet_ce_protobuf_schema);
	SET_LONG(rv, "version", le32(reply));
	set_case(rv, ZEND_STRL("state"), ratchet_ce_schema_state, state_cases[reply[4]]);
	SET_STRINGL(rv, "rootMessage", ver.root.text, ver.root.len);
	array_init_size(&files, ver.file_count);

	for (uint16_t i = 0; i < ver.file_count; i++) {
		zval text;

		ZVAL_STRINGL(&text, ver.files[i].text.text, ver.files[i].text.len);
		zend_symtable_str_update(Z_ARRVAL(files), ver.files[i].path.text, ver.files[i].path.len,
		                         &text);
	}

	set_owned(rv, ZEND_STRL("files"), &files);
	arena_free(&arena);
	rrc_ext_free(reply);
	return true;
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, show)
{
	zend_string *topic;
	zend_long version = 0;
	bool version_null = true;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(version, version_null)
	ZEND_PARSE_PARAMETERS_END();

	if (!topic_check(topic) || (!version_null && !version_check(version, 2))) {
		RETURN_THROWS();
	}

	/* 0 asks for the newest version that is not retired. */
	if (!schemas_show(ZEND_THIS, topic, version_null ? 0 : (uint32_t) version, return_value)) {
		RETURN_THROWS();
	}
}

static bool schema_compile_set(zval *return_value, HashTable *schemas, uint32_t arg_num);

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, compileAccepted)
{
	zend_string *topic;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(topic)
	ZEND_PARSE_PARAMETERS_END();

	if (!topic_check(topic)) {
		RETURN_THROWS();
	}

	uint8_t *reply = NULL;
	size_t reply_len = 0;

	if (!pb_call(ZEND_THIS, "list", topic, NULL, 0, &reply, &reply_len, NULL)) {
		RETURN_THROWS();
	}

	uint32_t count = reply_len >= 4 ? le32(reply) : 0;

	if (reply_len < 4 || (reply_len - 4) / 8 != count || (reply_len - 4) % 8 != 0) {
		rrc_ext_free(reply);
		throw_reply("list", topic);
		RETURN_THROWS();
	}

	zval accepted;

	array_init(&accepted);

	for (uint32_t i = 0; i < count; i++) {
		const uint8_t *row = reply + 4 + (size_t) i * 8;
		zval schema;

		if (row[4] != RR_PB_VS_ACTIVE && row[4] != RR_PB_VS_DEPRECATED) {
			continue;
		}

		if (!schemas_show(ZEND_THIS, topic, le32(row), &schema)) {
			rrc_ext_free(reply);
			zval_ptr_dtor(&accepted);
			RETURN_THROWS();
		}

		/* Null: the version went in between. One that was retired in between is left out later. */
		if (Z_TYPE(schema) == IS_OBJECT) {
			add_next_index_zval(&accepted, &schema);
		}
	}

	rrc_ext_free(reply);

	if (zend_hash_num_elements(Z_ARRVAL(accepted)) == 0) {
		zval_ptr_dtor(&accepted);
		RETURN_NULL();
	}

	bool ok = schema_compile_set(return_value, Z_ARRVAL(accepted), 0);

	zval_ptr_dtor(&accepted);

	if (!ok) {
		if (!EG(exception)) {
			RETURN_NULL();
		}

		RETURN_THROWS();
	}
}

/* deprecate, retire and purge: the request is the version number, the reply is empty. */
static void schemas_change(INTERNAL_FUNCTION_PARAMETERS, const char *op)
{
	zend_string *topic;
	zend_long version;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_LONG(version)
	ZEND_PARSE_PARAMETERS_END();

	if (!topic_check(topic) || !version_check(version, 2)) {
		RETURN_THROWS();
	}

	uint8_t body[4], *reply = NULL;
	size_t reply_len = 0;

	put32(body, (uint32_t) version);

	if (!pb_call(ZEND_THIS, op, topic, body, sizeof(body), &reply, &reply_len, NULL)) {
		RETURN_THROWS();
	}

	rrc_ext_free(reply);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, deprecate)
{
	schemas_change(INTERNAL_FUNCTION_PARAM_PASSTHRU, "deprecate");
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, retire)
{
	schemas_change(INTERNAL_FUNCTION_PARAM_PASSTHRU, "retire");
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, purge)
{
	schemas_change(INTERNAL_FUNCTION_PARAM_PASSTHRU, "purge");
}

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

/* A schema compiled in this process */

typedef struct compiled_schema {
	arena_t arena;         /* holds the table */
	rr_pb_vtable_t *table; /* NULL until compile() made it */
	zend_object std;
} compiled_schema_t;

static zend_object_handlers compiled_schema_handlers;

static compiled_schema_t *compiled_from(zend_object *obj)
{
	return (compiled_schema_t *) ((char *) obj - offsetof(compiled_schema_t, std));
}

static zend_object *compiled_schema_create(zend_class_entry *ce)
{
	compiled_schema_t *s = zend_object_alloc(sizeof(*s), ce);

	s->arena.head = NULL;
	s->table = NULL;
	zend_object_std_init(&s->std, ce);
	object_properties_init(&s->std, ce);
	s->std.handlers = &compiled_schema_handlers;
	return &s->std;
}

static void compiled_schema_free(zend_object *obj)
{
	compiled_schema_t *s = compiled_from(obj);

	arena_free(&s->arena);
	s->table = NULL;
	zend_object_std_dtor(obj);
}

void ratchet_protobuf_minit(void)
{
	ratchet_ce_compiled_schema->create_object = compiled_schema_create;
	memcpy(&compiled_schema_handlers, zend_get_std_object_handlers(), sizeof(zend_object_handlers));
	compiled_schema_handlers.offset = offsetof(compiled_schema_t, std);
	compiled_schema_handlers.free_obj = compiled_schema_free;
	compiled_schema_handlers.clone_obj = NULL;
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, __construct)
{
	ZEND_PARSE_PARAMETERS_NONE();
}

/* Throw for a schema that does not compile. sources has the files err names. */
static void throw_compile(rr_pb_perr_t code, const rr_pb_error_t *err, const rr_pb_source_t *sources,
                          uint16_t count)
{
	zend_class_entry *ce = ratchet_ce_schema_compile_exception;
	const char *reason = err->text != NULL && err->text[0] != '\0'
	                         ? err->text
	                         : (code == RR_PB_PERR_LIMIT ? "over a limit of the schema language"
	                                                     : "the schema does not compile");
	const rr_pb_source_t *file = err->code != RR_PB_PERR_OK && err->file < count
	                                 ? &sources[err->file]
	                                 : NULL;
	size_t subject_len = err->subject.text != NULL ? err->subject.len : 0;
	zend_object *e;

	if (subject_len > 200) {
		subject_len = 200;
	}

	if (file != NULL && err->line > 0) {
		e = zend_throw_exception_ex(ce, 0, "%.*s:%u:%u: %s%s%.*s", (int) file->path.len,
		                            file->path.text, (unsigned) err->line, (unsigned) err->col,
		                            reason, subject_len > 0 ? ": " : "", (int) subject_len,
		                            subject_len > 0 ? err->subject.text : "");
	} else if (file != NULL) {
		e = zend_throw_exception_ex(ce, 0, "%.*s: %s%s%.*s", (int) file->path.len, file->path.text,
		                            reason, subject_len > 0 ? ": " : "", (int) subject_len,
		                            subject_len > 0 ? err->subject.text : "");
	} else {
		e = zend_throw_exception_ex(ce, 0, "%s%s%.*s", reason, subject_len > 0 ? ": " : "",
		                            (int) subject_len, subject_len > 0 ? err->subject.text : "");
	}

	if (file != NULL) {
		zend_update_property_stringl(ce, e, ZEND_STRL("sourceFile"), file->path.text, file->path.len);
	} else {
		zend_update_property_null(ce, e, ZEND_STRL("sourceFile"));
	}

	zend_update_property_long(ce, e, ZEND_STRL("sourceLine"), file != NULL ? err->line : 0);
	zend_update_property_long(ce, e, ZEND_STRL("sourceColumn"), file != NULL ? err->col : 0);
	zend_update_property_stringl(ce, e, ZEND_STRL("subject"),
	                             subject_len > 0 ? err->subject.text : "", subject_len);
	zend_update_property_string(ce, e, ZEND_STRL("reason"), reason);
}

/* Compile the files (file name to text) into a new CompiledSchema. */
static void schema_compile(zval *return_value, const zend_string *root, HashTable *files)
{
	rr_pb_source_t sources[RR_PB_MAX_BUNDLE_FILES];
	uint16_t count = 0;

	if (!files_read(files, 2, sources, &count)) {
		RETURN_THROWS();
	}

	/* The bundle must be one the extension would take. */
	rr_pb_ver_t ver = {0};

	ver.root.text = ZSTR_VAL(root);
	ver.root.len = ZSTR_LEN(root);
	ver.files = sources;
	ver.file_count = count;

	if (rr_pb_bundle_size(&ver) == 0) {
		zend_argument_value_error(2, "must be a bundle within the limits of the extension: %u "
		                             "files, %u bytes in all",
		                          (unsigned) RR_PB_MAX_BUNDLE_FILES,
		                          (unsigned) RR_PB_MAX_BUNDLE_BYTES);
		RETURN_THROWS();
	}

	arena_t scratch = {NULL};
	rr_pb_alloc_t scratch_alloc = {&scratch, arena_alloc};
	rr_pb_bundle_t bundle = {sources, count, 0, {ZSTR_VAL(root), ZSTR_LEN(root)}};
	rr_pb_schema_t *schema = NULL;
	rr_pb_error_t err = {0};
	rr_pb_perr_t rc = rr_pb_compile(&scratch_alloc, &scratch_alloc, &bundle, &schema, &err);

	if (rc != RR_PB_PERR_OK || schema == NULL) {
		throw_compile(rc, &err, sources, count);
		arena_free(&scratch);
		RETURN_THROWS();
	}

	object_init_ex(return_value, ratchet_ce_compiled_schema);

	compiled_schema_t *s = compiled_from(Z_OBJ_P(return_value));
	rr_pb_alloc_t out_alloc = {&s->arena, arena_alloc};

	rc = rr_pb_vtable_build(&out_alloc, &scratch_alloc, schema, &s->table);
	arena_free(&scratch);

	if (rc != RR_PB_PERR_OK || s->table == NULL) {
		rr_pb_error_t none = {0};

		s->table = NULL;
		zval_ptr_dtor(return_value);
		ZVAL_UNDEF(return_value);
		throw_compile(rc, &none, sources, count);
		RETURN_THROWS();
	}

	zval versions;

	zend_update_property_str(ratchet_ce_compiled_schema, Z_OBJ_P(return_value),
	                         ZEND_STRL("rootMessage"), (zend_string *) root);
	ZVAL_EMPTY_ARRAY(&versions);
	zend_update_property(ratchet_ce_compiled_schema, Z_OBJ_P(return_value), ZEND_STRL("versions"),
	                     &versions);
}

static const char *const viol_texts[] = {
    "a rule of compatibility is broken",
    "the type of a field changed",
    "a field changed between singular and repeated",
    "a field moved into or out of a oneof",
    "two types became one, or one became two",
    "a number of an earlier version is neither used nor reserved",
    "a number that an earlier version reserved is used again",
    "the versions together are over a limit"};

/*
 * Compile ProtobufSchema objects as the versions of one topic into a new CompiledSchema: the
 * extension's own merge of the versions that are active or deprecated. False with an exception.
 * With arg_num 0 the objects come from a server: no version to compile gives false with no
 * exception.
 */
static bool schema_compile_set(zval *return_value, HashTable *schemas, uint32_t arg_num)
{
	uint32_t count = zend_hash_num_elements(schemas), n = 0;
	arena_t scratch = {NULL};
	rr_pb_alloc_t scratch_alloc = {&scratch, arena_alloc};
	zval *entry;

	if (count == 0 || count > RR_PB_MAX_VERSIONS + RR_PB_MAX_RETIRED) {
		if (arg_num != 0) {
			zend_argument_value_error(arg_num, "must have 1 to %u versions",
			                          (unsigned) (RR_PB_MAX_VERSIONS + RR_PB_MAX_RETIRED));
		}

		return false;
	}

	rr_pb_ver_t *vers = arena_alloc(&scratch, count * sizeof(*vers));

	ZEND_HASH_FOREACH_VAL(schemas, entry) {
		ZVAL_DEREF(entry);

		if (Z_TYPE_P(entry) != IS_OBJECT || Z_OBJCE_P(entry) != ratchet_ce_protobuf_schema) {
			zend_argument_type_error(arg_num != 0 ? arg_num : 1,
			                         "must hold only RatchetRelay\\Extension\\Protobuf\\"
			                         "ProtobufSchema objects, %s found",
			                         zend_zval_value_name(entry));
			goto fail;
		}

		zval rv[4];
		zend_class_entry *ce = ratchet_ce_protobuf_schema;
		zval *number = zend_read_property(ce, Z_OBJ_P(entry), ZEND_STRL("version"), 0, &rv[0]);
		zval *state = zend_read_property(ce, Z_OBJ_P(entry), ZEND_STRL("state"), 0, &rv[1]);
		zval *root = zend_read_property(ce, Z_OBJ_P(entry), ZEND_STRL("rootMessage"), 0, &rv[2]);
		zval *files = zend_read_property(ce, Z_OBJ_P(entry), ZEND_STRL("files"), 0, &rv[3]);

		if (EG(exception) || Z_TYPE_P(number) != IS_LONG || Z_TYPE_P(state) != IS_OBJECT ||
		    Z_TYPE_P(root) != IS_STRING || Z_TYPE_P(files) != IS_ARRAY) {
			goto fail;
		}

		if (Z_LVAL_P(number) < 1 || Z_LVAL_P(number) >= UINT32_MAX) {
			zend_argument_value_error(arg_num != 0 ? arg_num : 1,
			                          "has a version number that is not from 1 to %u",
			                          UINT32_MAX - 1);
			goto fail;
		}

		const zend_string *state_name = Z_STR_P(zend_enum_fetch_case_name(Z_OBJ_P(state)));
		rr_pb_ver_t ver = {0};

		ver.number = (uint32_t) Z_LVAL_P(number);
		ver.state = zend_string_equals_literal(state_name, "Active")
		                ? RR_PB_VS_ACTIVE
		                : (zend_string_equals_literal(state_name, "Deprecated") ? RR_PB_VS_DEPRECATED
		                                                                        : RR_PB_VS_RETIRED);

		/* A retired version takes no part, and a purged one has no text: it keeps its number. */
		if (ver.state != RR_PB_VS_RETIRED) {
			if (Z_STRLEN_P(root) == 0 || Z_STRLEN_P(root) > RR_PB_MAX_NAME_BYTES) {
				zend_argument_value_error(arg_num != 0 ? arg_num : 1,
				                          "has version %u with a root message name that does not "
				                          "have 1 to %u bytes",
				                          (unsigned) ver.number, (unsigned) RR_PB_MAX_NAME_BYTES);
				goto fail;
			}

			ver.root.text = Z_STRVAL_P(root);
			ver.root.len = Z_STRLEN_P(root);
			ver.files = arena_alloc(&scratch, RR_PB_MAX_BUNDLE_FILES * sizeof(rr_pb_source_t));

			if (!files_read(Z_ARRVAL_P(files), arg_num != 0 ? arg_num : 1, ver.files,
			                &ver.file_count)) {
				goto fail;
			}

			if (rr_pb_bundle_size(&ver) == 0) {
				zend_argument_value_error(arg_num != 0 ? arg_num : 1,
				                          "has version %u with a bundle over the limits of the "
				                          "extension: %u files, %u bytes in all",
				                          (unsigned) ver.number, (unsigned) RR_PB_MAX_BUNDLE_FILES,
				                          (unsigned) RR_PB_MAX_BUNDLE_BYTES);
				goto fail;
			}
		}

		/* Numbers rise in a blob: put the version in its place. */
		uint32_t at = n;

		while (at > 0 && vers[at - 1].number >= ver.number) {
			if (vers[at - 1].number == ver.number) {
				zend_argument_value_error(arg_num != 0 ? arg_num : 1, "has version %u twice",
				                          (unsigned) ver.number);
				goto fail;
			}

			vers[at] = vers[at - 1];
			at--;
		}

		vers[at] = ver;
		n++;
	} ZEND_HASH_FOREACH_END();

	uint32_t accepted = 0;
	const rr_pb_ver_t *newest = NULL;

	for (uint32_t i = 0; i < n; i++) {
		if (vers[i].state != RR_PB_VS_RETIRED) {
			accepted++;
			newest = &vers[i];
		}
	}

	if (accepted == 0 || accepted > RR_PB_MAX_VERSIONS) {
		if (arg_num != 0 || accepted != 0) {
			zend_argument_value_error(arg_num != 0 ? arg_num : 1,
			                          "must have 1 to %u versions that are active or deprecated, "
			                          "%u found",
			                          (unsigned) RR_PB_MAX_VERSIONS, (unsigned) accepted);
		}

		goto fail;
	}

	object_init_ex(return_value, ratchet_ce_compiled_schema);

	compiled_schema_t *s = compiled_from(Z_OBJ_P(return_value));
	rr_pb_alloc_t out_alloc = {&s->arena, arena_alloc};
	rr_pb_blob_t blob = {vers[n - 1].number + 1, vers, n};
	rr_pb_viol_t viol_item = {0};
	rr_pb_diag_t diag = {0};
	rr_pb_set_t set = {0};

	diag.viol.items = &viol_item;
	diag.viol.cap = 1;

	rr_pb_perr_t rc = rr_pb_set_build(&out_alloc, &scratch_alloc, &blob, NULL, &set, &diag);

	if (rc != RR_PB_PERR_OK || set.table == NULL || set.slot_count == 0) {
		zend_class_entry *ce = ratchet_ce_schema_compile_exception;
		const rr_pb_ver_t *bad = NULL;

		for (uint32_t i = 0; i < n; i++) {
			if (vers[i].number == diag.version) {
				bad = &vers[i];
			}
		}

		if (rc == RR_PB_PERR_COMPAT) {
			unsigned code = diag.viol.count > 0 ? (unsigned) viol_item.code : 0;
			const char *reason = viol_texts[code < sizeof(viol_texts) / sizeof(viol_texts[0]) ? code : 0];
			size_t name_len = diag.viol.count > 0 && viol_item.name.text != NULL ? viol_item.name.len : 0;
			zend_object *e;

			if (name_len > 200) {
				name_len = 200;
			}

			if (diag.viol.count > 0 && viol_item.number != 0) {
				e = zend_throw_exception_ex(
				    ce, 0, "version %u is not compatible with the versions before it: %s, number "
				           "%u in %.*s",
				    (unsigned) diag.version, reason, (unsigned) viol_item.number, (int) name_len,
				    name_len > 0 ? viol_item.name.text : "");
			} else {
				e = zend_throw_exception_ex(
				    ce, 0, "version %u is not compatible with the versions before it: %s%s%.*s",
				    (unsigned) diag.version, reason, name_len > 0 ? ": " : "", (int) name_len,
				    name_len > 0 ? viol_item.name.text : "");
			}

			zend_update_property_null(ce, e, ZEND_STRL("sourceFile"));
			zend_update_property_long(ce, e, ZEND_STRL("sourceLine"), 0);
			zend_update_property_long(ce, e, ZEND_STRL("sourceColumn"), 0);
			zend_update_property_stringl(ce, e, ZEND_STRL("subject"),
			                             name_len > 0 ? viol_item.name.text : "", name_len);
			zend_update_property_string(ce, e, ZEND_STRL("reason"), reason);
		} else if (bad != NULL && bad->files != NULL) {
			throw_compile(rc, &diag.err, bad->files, bad->file_count);
		} else {
			rr_pb_error_t none = {0};

			throw_compile(rc, &none, NULL, 0);
		}

		s->table = NULL;
		zval_ptr_dtor(return_value);
		ZVAL_UNDEF(return_value);
		goto fail;
	}

	s->table = set.table;

	zval versions;

	array_init_size(&versions, set.slot_count);

	for (uint8_t i = 0; i < set.slot_count && i < RR_PB_MAX_VERSIONS; i++) {
		add_next_index_long(&versions, set.versions[i]);
	}

	zend_update_property_stringl(ratchet_ce_compiled_schema, Z_OBJ_P(return_value),
	                             ZEND_STRL("rootMessage"), newest->root.text, newest->root.len);
	set_owned(return_value, ZEND_STRL("versions"), &versions);
	arena_free(&scratch);
	return true;

fail:
	arena_free(&scratch);
	return false;
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, compileVersions)
{
	HashTable *schemas;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_ARRAY_HT(schemas)
	ZEND_PARSE_PARAMETERS_END();

	if (!schema_compile_set(return_value, schemas, 1)) {
		RETURN_THROWS();
	}
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, compile)
{
	zend_string *root;
	HashTable *files;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(root)
		Z_PARAM_ARRAY_HT(files)
	ZEND_PARSE_PARAMETERS_END();

	if (!root_check(root, 1)) {
		RETURN_THROWS();
	}

	schema_compile(return_value, root, files);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, compileFiles)
{
	zend_string *root;
	HashTable *paths;
	zval files;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_PATH_STR(root)
		Z_PARAM_ARRAY_HT(paths)
	ZEND_PARSE_PARAMETERS_END();

	if (!root_check(root, 1) || !paths_read(paths, 2, &files)) {
		RETURN_THROWS();
	}

	schema_compile(return_value, root, Z_ARRVAL(files));
	zval_ptr_dtor(&files);
}

ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, validate)
{
	zend_string *message;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(message)
	ZEND_PARSE_PARAMETERS_END();

	const compiled_schema_t *s = compiled_from(Z_OBJ_P(ZEND_THIS));

	if (s->table == NULL) {
		zend_throw_error(NULL, "RatchetRelay\\Extension\\Protobuf\\CompiledSchema is not compiled");
		RETURN_THROWS();
	}

	rr_pb_verdict_t v = {0};
	rr_pb_vcode_t code =
	    rr_pb_validate(s->table, (const uint8_t *) ZSTR_VAL(message), ZSTR_LEN(message), &v);

	if (code == RR_PB_V_OK) {
		RETURN_NULL();
	}

	char text[256];
	size_t text_len = rr_pb_verdict_text(&v, text, sizeof(text));
	zval path;
	unsigned index = (unsigned) code >= 1 && (unsigned) code <= 10 ? (unsigned) code - 1 : 0;

	object_init_ex(return_value, ratchet_ce_message_violation);
	set_case(return_value, ZEND_STRL("code"), ratchet_ce_violation_code, violation_cases[index]);
	SET_LONG(return_value, "field", v.field);
	array_init_size(&path, v.depth);

	for (uint8_t i = 0; i < v.depth && i < RR_PB_MAX_NEST; i++) {
		add_next_index_long(&path, v.path[i]);
	}

	set_owned(return_value, ZEND_STRL("path"), &path);
	SET_LONG(return_value, "offset", v.offset);
	SET_STRINGL(return_value, "text", text, text_len);
}
