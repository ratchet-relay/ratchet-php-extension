/* The RatchetRelay\Admin classes: topics, ACL rules and extension calls. */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <inttypes.h>

#include "php.h"
#include "Zend/zend_enum.h"
#include "Zend/zend_exceptions.h"
#include "ext/date/php_date.h"
#include "php_ratchet.h"

/* Room for "what failed" texts that name a topic. */
#define WHAT_MAX (RRC_TOPIC_NAME_MAX + 64)

/* The cases of the enums, in the order of the bits and values of the library. */
static const char *const action_cases[] = {"Publish", "Consume", "Admin", "Monitor"};
static const char *const setting_cases[] = {"Retention", "MaxMessageBytes", "SegmentBytes"};
static const char *const encryption_cases[] = {"ServerDefault", "On", "Off"};

_Static_assert(RRC_ACL_PUBLISH == 1 && RRC_ACL_CONSUME == 2 && RRC_ACL_ADMIN == 4 &&
                   RRC_ACL_MONITOR == 8,
               "action_cases is in bit order");
_Static_assert(RRC_ALTER_RETENTION == 1 && RRC_ALTER_MAX_MESSAGE == 2 && RRC_ALTER_SEGMENT == 4,
               "setting_cases is in bit order");
_Static_assert(RRC_ENC_DEFAULT == 0 && RRC_ENC_ON == 1 && RRC_ENC_OFF == 2,
               "encryption_cases is in value order");

/* Property helpers. The classes are final and have no parent, so the class is the scope. */

#define SET_LONG(zv, name, v) \
	zend_update_property_long(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (zend_long) (v))
#define SET_BOOL(zv, name, v) \
	zend_update_property_bool(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (v) ? 1 : 0)
#define SET_STRING(zv, name, s) \
	zend_update_property_string(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (s))
#define SET_STRINGL(zv, name, s, len) \
	zend_update_property_stringl(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (s), (len))
#define SET_NULL(zv, name) zend_update_property_null(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name))
#define SET_ZVAL(zv, name, value) \
	zend_update_property(Z_OBJCE_P(zv), Z_OBJ_P(zv), ZEND_STRL(name), (value))

/* Set a property to a new value that the property then owns. */
static void set_owned(zval *obj, const char *name, size_t len, zval *value)
{
	zend_update_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, value);
	zval_ptr_dtor(value);
}

/* Read a property. NULL with an exception when it is not set. */
static zval *get(zval *obj, const char *name, size_t len, zval *rv)
{
	zval *zv = zend_read_property(Z_OBJCE_P(obj), Z_OBJ_P(obj), name, len, 0, rv);

	return EG(exception) ? NULL : zv;
}

/* The index of an enum case in a list of case names. */
static uint32_t case_index(zend_object *obj, const char *const *names, uint32_t count)
{
	zend_string *name = Z_STR_P(zend_enum_fetch_case_name(obj));

	for (uint32_t i = 0; i < count; i++) {
		if (zend_string_equals_cstr(name, names[i], strlen(names[i]))) {
			return i;
		}
	}

	return 0;
}

/* The cases of the set bits, as a list. */
static void bits_to_cases(zval *list, uint32_t bits, zend_class_entry *ce, const char *const *names,
                          uint32_t count)
{
	array_init(list);

	for (uint32_t i = 0; i < count; i++) {
		if (bits & (1u << i)) {
			zval c;

			ZVAL_OBJ_COPY(&c, zend_enum_get_case_cstr(ce, names[i]));
			add_next_index_zval(list, &c);
		}
	}
}

/* The private constructors: the extension makes these objects, a program does not. */
#define PRIVATE_CONSTRUCTOR(cls)        \
	ZEND_METHOD(cls, __construct)       \
	{                                   \
		ZEND_PARSE_PARAMETERS_NONE();   \
	}

/* The constructors of the result values, which a test uses to fake a server. */
#define VALUE_CONSTRUCTOR(cls)                                        \
	ZEND_METHOD(cls, __construct)                                     \
	{                                                                 \
		ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU);    \
	}

PRIVATE_CONSTRUCTOR(RatchetRelay_Admin_Admin)
PRIVATE_CONSTRUCTOR(RatchetRelay_Admin_Topics)
PRIVATE_CONSTRUCTOR(RatchetRelay_Admin_Acls)
PRIVATE_CONSTRUCTOR(RatchetRelay_Admin_Extensions)
PRIVATE_CONSTRUCTOR(RatchetRelay_Admin_Retention)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_TopicInfo)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_UpdateImpact)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_DeleteImpact)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_ExtensionImpact)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_AclTable)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_AclRule)
VALUE_CONSTRUCTOR(RatchetRelay_Admin_ExtensionReply)

/* The service objects: each holds the client whose connection it uses. */

void ratchet_service_new(zval *rv, zend_class_entry *ce, zend_object *client)
{
	zval zc;

	object_init_ex(rv, ce);
	ZVAL_OBJ(&zc, client);
	zend_update_property(ce, Z_OBJ_P(rv), ZEND_STRL("client"), &zc);
}

zend_object *ratchet_service_client(zval *this)
{
	zval rv;
	zval *zv = get(this, ZEND_STRL("client"), &rv);

	return zv != NULL && Z_TYPE_P(zv) == IS_OBJECT ? Z_OBJ_P(zv) : NULL;
}

ZEND_METHOD(RatchetRelay_Client, admin)
{
	ZEND_PARSE_PARAMETERS_NONE();

	if (!ratchet_client_check_open(Z_OBJ_P(ZEND_THIS))) {
		RETURN_THROWS();
	}

	ratchet_service_new(return_value, ratchet_ce_admin, Z_OBJ_P(ZEND_THIS));
}

static void admin_service(INTERNAL_FUNCTION_PARAMETERS, zend_class_entry *ce)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zend_object *client = ratchet_service_client(ZEND_THIS);

	if (client == NULL) {
		RETURN_THROWS();
	}

	ratchet_service_new(return_value, ce, client);
}

ZEND_METHOD(RatchetRelay_Admin_Admin, topics)
{
	admin_service(INTERNAL_FUNCTION_PARAM_PASSTHRU, ratchet_ce_topics);
}

ZEND_METHOD(RatchetRelay_Admin_Admin, acls)
{
	admin_service(INTERNAL_FUNCTION_PARAM_PASSTHRU, ratchet_ce_acls);
}

ZEND_METHOD(RatchetRelay_Admin_Admin, extensions)
{
	admin_service(INTERNAL_FUNCTION_PARAM_PASSTHRU, ratchet_ce_extensions);
}

/* Retention */

enum { RETENTION_TIME, RETENTION_FOREVER, RETENTION_DEFAULT };

static void retention_new(zval *rv, int kind, zend_long ms)
{
	object_init_ex(rv, ratchet_ce_retention);

	if (kind == RETENTION_TIME) {
		SET_LONG(rv, "milliseconds", ms);
	} else {
		SET_NULL(rv, "milliseconds");
	}

	SET_BOOL(rv, "forever", kind == RETENTION_FOREVER);
	SET_BOOL(rv, "serverDefault", kind == RETENTION_DEFAULT);
}

/* The retention the server reports: 0 keeps for ever. */
static void retention_from_server(zval *rv, uint64_t ms)
{
	retention_new(rv, ms == 0 ? RETENTION_FOREVER : RETENTION_TIME, (zend_long) ms);
}

/* Read a Retention object. False with an exception when it was not made by its factories. */
static bool retention_read(zval *obj, int *kind, zend_long *ms)
{
	zval rv1, rv2, rv3;
	zval *zms = get(obj, ZEND_STRL("milliseconds"), &rv1);
	zval *forever = zms != NULL ? get(obj, ZEND_STRL("forever"), &rv2) : NULL;
	zval *dflt = forever != NULL ? get(obj, ZEND_STRL("serverDefault"), &rv3) : NULL;

	if (dflt == NULL) {
		return false;
	}

	*ms = Z_TYPE_P(zms) == IS_LONG ? Z_LVAL_P(zms) : 0;
	*kind = Z_TYPE_P(forever) == IS_TRUE
	            ? RETENTION_FOREVER
	            : (Z_TYPE_P(dflt) == IS_TRUE ? RETENTION_DEFAULT : RETENTION_TIME);

	return true;
}

ZEND_METHOD(RatchetRelay_Admin_Retention, ofMillis)
{
	zend_long ms;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_LONG(ms)
	ZEND_PARSE_PARAMETERS_END();

	if (ms < 1) {
		zend_argument_value_error(1, "must be 1 or more");
		RETURN_THROWS();
	}

	retention_new(return_value, RETENTION_TIME, ms);
}

ZEND_METHOD(RatchetRelay_Admin_Retention, forever)
{
	ZEND_PARSE_PARAMETERS_NONE();

	retention_new(return_value, RETENTION_FOREVER, 0);
}

ZEND_METHOD(RatchetRelay_Admin_Retention, serverDefault)
{
	ZEND_PARSE_PARAMETERS_NONE();

	retention_new(return_value, RETENTION_DEFAULT, 0);
}

/* Lists of extension names */

/*
 * Check a list of extension names and copy it into a new list. False with a ValueError or
 * TypeError for argument arg_num: more than RRC_EXTS_MAX names, a name that is not a string, is
 * empty, too long or holds a null byte, or a name that is in the list or in other already.
 */
static bool names_check(HashTable *names, uint32_t arg_num, const zval *other, zval *out)
{
	zval *entry;

	if (zend_hash_num_elements(names) > RRC_EXTS_MAX) {
		zend_argument_value_error(arg_num, "must have at most %u names", (unsigned) RRC_EXTS_MAX);
		return false;
	}

	array_init(out);

	ZEND_HASH_FOREACH_VAL(names, entry) {
		ZVAL_DEREF(entry);

		if (Z_TYPE_P(entry) != IS_STRING) {
			zend_argument_type_error(arg_num, "must hold only strings, %s found",
			                         zend_zval_value_name(entry));
			goto fail;
		}

		if (Z_STRLEN_P(entry) == 0 || Z_STRLEN_P(entry) > RRC_EXT_NAME_MAX ||
		    strlen(Z_STRVAL_P(entry)) != Z_STRLEN_P(entry)) {
			zend_argument_value_error(arg_num, "must hold extension names of 1 to %u bytes",
			                          (unsigned) RRC_EXT_NAME_MAX);
			goto fail;
		}

		zval *seen;

		ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(out), seen) {
			if (zend_string_equals(Z_STR_P(seen), Z_STR_P(entry))) {
				zend_argument_value_error(arg_num, "names \"%s\" twice", Z_STRVAL_P(entry));
				goto fail;
			}
		} ZEND_HASH_FOREACH_END();

		if (other != NULL) {
			ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(other), seen) {
				if (zend_string_equals(Z_STR_P(seen), Z_STR_P(entry))) {
					zend_argument_value_error(arg_num, "names \"%s\", which is also enabled",
					                          Z_STRVAL_P(entry));
					goto fail;
				}
			} ZEND_HASH_FOREACH_END();
		}

		Z_ADDREF_P(entry);
		add_next_index_zval(out, entry);
	} ZEND_HASH_FOREACH_END();

	return true;

fail:
	zval_ptr_dtor(out);
	ZVAL_UNDEF(out);
	return false;
}

/* The names of a checked list as C strings. The caller frees the array, not the strings. */
static const char **names_array(const zval *list, size_t *count)
{
	uint32_t n = zend_hash_num_elements(Z_ARRVAL_P(list));
	const char **out = n > 0 ? safe_emalloc(n, sizeof(char *), 0) : NULL;
	zval *entry;
	uint32_t i = 0;

	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(list), entry) {
		out[i++] = Z_STRVAL_P(entry);
	} ZEND_HASH_FOREACH_END();

	*count = n;
	return out;
}

/* TopicOptions */

ZEND_METHOD(RatchetRelay_Admin_TopicOptions, __construct)
{
	zend_long partitions = 0, max_message = 0, segment = 0;
	bool partitions_null = true, max_message_null = true, segment_null = true;
	zval *retention = NULL, *encryption = NULL;
	zend_string *group = NULL;
	bool create_group = false;
	HashTable *extensions = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 8)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(partitions, partitions_null)
		Z_PARAM_LONG_OR_NULL(max_message, max_message_null)
		Z_PARAM_LONG_OR_NULL(segment, segment_null)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(retention, ratchet_ce_retention)
		Z_PARAM_OBJECT_OF_CLASS(encryption, ratchet_ce_encryption)
		Z_PARAM_PATH_STR_OR_NULL(group)
		Z_PARAM_BOOL(create_group)
		Z_PARAM_ARRAY_HT(extensions)
	ZEND_PARSE_PARAMETERS_END();

	if (!partitions_null && (partitions < 1 || partitions > UINT32_MAX)) {
		zend_argument_value_error(1, "must be from 1 to %u", UINT32_MAX);
		RETURN_THROWS();
	}

	if (!max_message_null && max_message < 1) {
		zend_argument_value_error(2, "must be 1 or more");
		RETURN_THROWS();
	}

	if (!segment_null && segment < 1) {
		zend_argument_value_error(3, "must be 1 or more");
		RETURN_THROWS();
	}

	if (group != NULL && (ZSTR_LEN(group) == 0 || ZSTR_LEN(group) > RRC_TOPIC_NAME_MAX)) {
		zend_argument_value_error(6, "must have 1 to %u bytes", (unsigned) RRC_TOPIC_NAME_MAX);
		RETURN_THROWS();
	}

	if (create_group && group == NULL) {
		zend_argument_value_error(7, "must be false without a group name");
		RETURN_THROWS();
	}

	zval names;

	if (extensions != NULL) {
		if (!names_check(extensions, 8, NULL, &names)) {
			RETURN_THROWS();
		}
	} else {
		array_init(&names);
	}

	zval *this = ZEND_THIS;

	if (partitions_null) {
		SET_NULL(this, "partitions");
	} else {
		SET_LONG(this, "partitions", partitions);
	}

	if (max_message_null) {
		SET_NULL(this, "maxMessageBytes");
	} else {
		SET_LONG(this, "maxMessageBytes", max_message);
	}

	if (segment_null) {
		SET_NULL(this, "segmentBytes");
	} else {
		SET_LONG(this, "segmentBytes", segment);
	}

	if (retention == NULL) {
		SET_NULL(this, "retention");
	} else {
		SET_ZVAL(this, "retention", retention);
	}

	if (encryption != NULL) {
		SET_ZVAL(this, "encryption", encryption);
	} else {
		zval dflt;

		ZVAL_OBJ(&dflt, zend_enum_get_case_cstr(ratchet_ce_encryption, "ServerDefault"));
		SET_ZVAL(this, "encryption", &dflt);
	}

	if (group == NULL) {
		SET_NULL(this, "group");
	} else {
		SET_STRINGL(this, "group", ZSTR_VAL(group), ZSTR_LEN(group));
	}

	SET_BOOL(this, "newGroup", create_group);
	set_owned(this, ZEND_STRL("extensions"), &names);
}

/* TopicInfo */

static void topic_info_new(zval *rv, const rrc_topic_info_t *t)
{
	zval retention, extensions;

	object_init_ex(rv, ratchet_ce_topic_info);

	SET_STRING(rv, "name", t->name);
	SET_LONG(rv, "id", t->topic_id);
	SET_STRING(rv, "group", t->group);
	SET_LONG(rv, "partitions", t->partitions);
	SET_LONG(rv, "maxMessageBytes", t->max_message_bytes);
	SET_LONG(rv, "segmentBytes", t->segment_bytes);
	retention_from_server(&retention, t->retention_ms);
	set_owned(rv, ZEND_STRL("retention"), &retention);
	SET_LONG(rv, "messageCount", t->messages);
	SET_BOOL(rv, "encrypted", t->encrypted);
	SET_LONG(rv, "settingsVersion", t->settings_version);
	SET_LONG(rv, "extensionVersion", t->ext_version);

	array_init(&extensions);

	for (size_t i = 0; i < t->extension_count && i < RRC_EXTS_MAX; i++) {
		add_next_index_string(&extensions, t->extensions[i]);
	}

	set_owned(rv, ZEND_STRL("extensions"), &extensions);
}

/*
 * Read the name and one version of a TopicInfo. The caller releases the name. False with an
 * exception when the TopicInfo is not set.
 */
static bool topic_info_read(zval *info, const char *version, size_t version_len, zend_string **name,
                            zend_long *out)
{
	zval rv1, rv2;
	zval *zname = get(info, ZEND_STRL("name"), &rv1);
	zval *zversion = zname != NULL ? get(info, version, version_len, &rv2) : NULL;

	if (zversion == NULL) {
		return false;
	}

	*name = zend_string_copy(Z_STR_P(zname));
	*out = Z_LVAL_P(zversion);
	return true;
}

/* Set the topic of a change, and release the name that topic_info_read gave. */
static void change_set_topic(zval *this, zend_string *name, zend_long version)
{
	zend_update_property_str(Z_OBJCE_P(this), Z_OBJ_P(this), ZEND_STRL("topic"), name);
	zend_string_release(name);
	SET_LONG(this, "expectedVersion", version);
}

/* TopicChange */

ZEND_METHOD(RatchetRelay_Admin_TopicChange, __construct)
{
	zval *topic, *retention = NULL;
	zend_string *name = NULL;
	zend_long max_message = 0, segment = 0, version = 0;
	bool max_message_null = true, segment_null = true;

	ZEND_PARSE_PARAMETERS_START(1, 4)
		Z_PARAM_OBJECT_OF_CLASS(topic, ratchet_ce_topic_info)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(retention, ratchet_ce_retention)
		Z_PARAM_LONG_OR_NULL(max_message, max_message_null)
		Z_PARAM_LONG_OR_NULL(segment, segment_null)
	ZEND_PARSE_PARAMETERS_END();

	if (retention != NULL) {
		int kind = 0;
		zend_long ms = 0;

		if (!retention_read(retention, &kind, &ms)) {
			RETURN_THROWS();
		}

		if (kind == RETENTION_DEFAULT) {
			zend_argument_value_error(
			    2, "must be a time or for ever: a topic that exists has no server default");
			RETURN_THROWS();
		}
	}

	if (!max_message_null && (max_message < 1 || max_message > UINT32_MAX)) {
		zend_argument_value_error(3, "must be from 1 to %u", UINT32_MAX);
		RETURN_THROWS();
	}

	if (!segment_null && segment < 1) {
		zend_argument_value_error(4, "must be 1 or more");
		RETURN_THROWS();
	}

	if (retention == NULL && max_message_null && segment_null) {
		zend_value_error("RatchetRelay\\Admin\\TopicChange needs at least one setting to change");
		RETURN_THROWS();
	}

	if (!topic_info_read(topic, ZEND_STRL("settingsVersion"), &name, &version)) {
		RETURN_THROWS();
	}

	zval *this = ZEND_THIS;

	change_set_topic(this, name, version);

	if (retention == NULL) {
		SET_NULL(this, "retention");
	} else {
		SET_ZVAL(this, "retention", retention);
	}

	if (max_message_null) {
		SET_NULL(this, "maxMessageBytes");
	} else {
		SET_LONG(this, "maxMessageBytes", max_message);
	}

	if (segment_null) {
		SET_NULL(this, "segmentBytes");
	} else {
		SET_LONG(this, "segmentBytes", segment);
	}
}

/* ExtensionChange */

ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, __construct)
{
	zval *topic;
	zend_string *name = NULL;
	HashTable *enable = NULL, *disable = NULL;
	zend_long version = 0;
	zval enable_list, disable_list;

	ZEND_PARSE_PARAMETERS_START(1, 3)
		Z_PARAM_OBJECT_OF_CLASS(topic, ratchet_ce_topic_info)
		Z_PARAM_OPTIONAL
		Z_PARAM_ARRAY_HT(enable)
		Z_PARAM_ARRAY_HT(disable)
	ZEND_PARSE_PARAMETERS_END();

	if (enable != NULL) {
		if (!names_check(enable, 2, NULL, &enable_list)) {
			RETURN_THROWS();
		}
	} else {
		array_init(&enable_list);
	}

	if (disable != NULL) {
		if (!names_check(disable, 3, &enable_list, &disable_list)) {
			zval_ptr_dtor(&enable_list);
			RETURN_THROWS();
		}
	} else {
		array_init(&disable_list);
	}

	if (zend_hash_num_elements(Z_ARRVAL(enable_list)) == 0 &&
	    zend_hash_num_elements(Z_ARRVAL(disable_list)) == 0) {
		zval_ptr_dtor(&enable_list);
		zval_ptr_dtor(&disable_list);
		zend_value_error("RatchetRelay\\Admin\\ExtensionChange needs at least one extension name");
		RETURN_THROWS();
	}

	if (!topic_info_read(topic, ZEND_STRL("extensionVersion"), &name, &version)) {
		zval_ptr_dtor(&enable_list);
		zval_ptr_dtor(&disable_list);
		RETURN_THROWS();
	}

	zval *this = ZEND_THIS;

	change_set_topic(this, name, version);
	set_owned(this, ZEND_STRL("enable"), &enable_list);
	set_owned(this, ZEND_STRL("disable"), &disable_list);
}

/* Topics */

ZEND_METHOD(RatchetRelay_Admin_Topics, create)
{
	zend_string *name;
	zval *options = NULL;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_PATH_STR(name)
		Z_PARAM_OPTIONAL
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(options, ratchet_ce_topic_options)
	ZEND_PARSE_PARAMETERS_END();

	rrc_topic_options_t o = {0};
	const char **extensions = NULL;

	if (options != NULL) {
		zval rv[8];
		zval *partitions = get(options, ZEND_STRL("partitions"), &rv[0]);
		zval *max_message = get(options, ZEND_STRL("maxMessageBytes"), &rv[1]);
		zval *segment = get(options, ZEND_STRL("segmentBytes"), &rv[2]);
		zval *retention = get(options, ZEND_STRL("retention"), &rv[3]);
		zval *encryption = get(options, ZEND_STRL("encryption"), &rv[4]);
		zval *group = get(options, ZEND_STRL("group"), &rv[5]);
		zval *create_group = get(options, ZEND_STRL("newGroup"), &rv[6]);
		zval *names = get(options, ZEND_STRL("extensions"), &rv[7]);

		if (EG(exception)) {
			RETURN_THROWS();
		}

		o.partitions = Z_TYPE_P(partitions) == IS_LONG ? (uint32_t) Z_LVAL_P(partitions) : 0;
		o.max_message_bytes = Z_TYPE_P(max_message) == IS_LONG ? (uint64_t) Z_LVAL_P(max_message) : 0;
		o.segment_bytes = Z_TYPE_P(segment) == IS_LONG ? (uint64_t) Z_LVAL_P(segment) : 0;

		if (Z_TYPE_P(retention) == IS_OBJECT) {
			int kind = 0;
			zend_long ms = 0;

			if (!retention_read(retention, &kind, &ms)) {
				RETURN_THROWS();
			}

			o.retention_ms = kind == RETENTION_FOREVER
			                     ? RRC_RETENTION_FOREVER
			                     : (kind == RETENTION_TIME ? (uint64_t) ms : RRC_RETENTION_DEFAULT);
		}

		o.encryption = (uint8_t) case_index(Z_OBJ_P(encryption), encryption_cases, 3);
		o.group = Z_TYPE_P(group) == IS_STRING ? Z_STRVAL_P(group) : NULL;
		o.create_group = Z_TYPE_P(create_group) == IS_TRUE;
		extensions = names_array(names, &o.extension_count);
		o.extensions = extensions;
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		if (extensions != NULL) {
			efree(extensions);
		}

		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	rrc_topic_created_t created = {0};
	rrc_status_t rc = rrc_topic_create(conn, ZSTR_VAL(name), &o, &created);

	if (extensions != NULL) {
		efree(extensions);
	}

	snprintf(what, sizeof(what), "create topic %s", ZSTR_VAL(name));

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	/* Read it back on the same connection: it is on the leader now. */
	rrc_topic_info_t *topics = NULL;
	size_t count = 0;

	rc = rrc_topic_list(conn, ZSTR_VAL(name), &topics, &count);
	snprintf(what, sizeof(what), "read topic %s after its create", ZSTR_VAL(name));

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	if (count == 0) {
		zend_class_entry *ce = ratchet_ce_created_but_not_read_exception;
		zend_object *e = zend_throw_exception_ex(
		    ce, 0, "topic %s was created with id %u, but was gone before it could be read",
		    ZSTR_VAL(name), created.topic_id);

		zend_update_property_str(ce, e, ZEND_STRL("topicName"), name);
		zend_update_property_long(ce, e, ZEND_STRL("topicId"), created.topic_id);
		RETURN_THROWS();
	}

	topic_info_new(return_value, &topics[0]);
	rrc_topic_free(topics);
}

/* Read the topics of a pattern. False with an exception. */
static bool topics_read(zval *this, const char *pattern, rrc_topic_info_t **topics, size_t *count)
{
	zend_object *client = ratchet_service_client(this);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		return false;
	}

	char what[WHAT_MAX];
	rrc_status_t rc = rrc_topic_list(conn, pattern, topics, count);

	snprintf(what, sizeof(what), "list topics %s", pattern != NULL ? pattern : "*");

	return ratchet_client_finish(client, rc, what, 0);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, get)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	if (ZSTR_LEN(name) == 0 || memchr(ZSTR_VAL(name), '*', ZSTR_LEN(name)) != NULL) {
		zend_argument_value_error(1, "must be a topic name, not a pattern");
		RETURN_THROWS();
	}

	rrc_topic_info_t *topics = NULL;
	size_t count = 0;

	if (!topics_read(ZEND_THIS, ZSTR_VAL(name), &topics, &count)) {
		RETURN_THROWS();
	}

	RETVAL_NULL();

	for (size_t i = 0; i < count; i++) {
		if (strcmp(topics[i].name, ZSTR_VAL(name)) == 0) {
			topic_info_new(return_value, &topics[i]);
			break;
		}
	}

	rrc_topic_free(topics);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, list)
{
	zend_string *pattern = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_PATH_STR_OR_NULL(pattern)
	ZEND_PARSE_PARAMETERS_END();

	rrc_topic_info_t *topics = NULL;
	size_t count = 0;

	if (!topics_read(ZEND_THIS, pattern != NULL ? ZSTR_VAL(pattern) : NULL, &topics, &count)) {
		RETURN_THROWS();
	}

	array_init_size(return_value, (uint32_t) count);

	for (size_t i = 0; i < count; i++) {
		zval info;

		topic_info_new(&info, &topics[i]);
		add_next_index_zval(return_value, &info);
	}

	rrc_topic_free(topics);
}

static void topics_alter(INTERNAL_FUNCTION_PARAMETERS, bool dry_run)
{
	zval *change;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(change, ratchet_ce_topic_change)
	ZEND_PARSE_PARAMETERS_END();

	zval rv[5];
	zval *name = get(change, ZEND_STRL("topic"), &rv[0]);
	zval *version = get(change, ZEND_STRL("expectedVersion"), &rv[1]);
	zval *retention = get(change, ZEND_STRL("retention"), &rv[2]);
	zval *max_message = get(change, ZEND_STRL("maxMessageBytes"), &rv[3]);
	zval *segment = get(change, ZEND_STRL("segmentBytes"), &rv[4]);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	rrc_topic_change_t c = {0};

	c.expected_version = (uint32_t) Z_LVAL_P(version);

	if (Z_TYPE_P(retention) == IS_OBJECT) {
		int kind = 0;
		zend_long ms = 0;

		if (!retention_read(retention, &kind, &ms)) {
			RETURN_THROWS();
		}

		c.mask |= RRC_ALTER_RETENTION;
		c.retention_ms = kind == RETENTION_TIME ? (uint64_t) ms : 0; /* 0 keeps for ever */
	}

	if (Z_TYPE_P(max_message) == IS_LONG) {
		c.mask |= RRC_ALTER_MAX_MESSAGE;
		c.max_message_bytes = (uint32_t) Z_LVAL_P(max_message);
	}

	if (Z_TYPE_P(segment) == IS_LONG) {
		c.mask |= RRC_ALTER_SEGMENT;
		c.segment_bytes = (uint64_t) Z_LVAL_P(segment);
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	rrc_topic_alter_info_t info = {0};
	rrc_status_t rc = rrc_topic_alter(conn, Z_STRVAL_P(name), &c, dry_run, 1, &info);

	snprintf(what, sizeof(what), "%s topic %s", dry_run ? "preview the change of" : "alter",
	         Z_STRVAL_P(name));

	/* A dry run is answered by the group of the topic, a change by the leader of the cluster. */
	if (!ratchet_client_finish(client, rc, what,
	                           RATCHET_FINISH_STALE | (dry_run ? RATCHET_FINISH_MOVE_ON_BUSY : 0))) {
		RETURN_THROWS();
	}

	zval list, old_retention, new_retention;

	object_init_ex(return_value, ratchet_ce_update_impact);
	SET_LONG(return_value, "topicId", info.topic_id);
	SET_LONG(return_value, "settingsVersion", info.settings_version);
	bits_to_cases(&list, info.changed, ratchet_ce_topic_setting, setting_cases, 3);
	set_owned(return_value, ZEND_STRL("changed"), &list);
	bits_to_cases(&list, info.reductions, ratchet_ce_topic_setting, setting_cases, 3);
	set_owned(return_value, ZEND_STRL("reductions"), &list);
	retention_from_server(&old_retention, info.old_retention_ms);
	set_owned(return_value, ZEND_STRL("oldRetention"), &old_retention);
	retention_from_server(&new_retention, info.new_retention_ms);
	set_owned(return_value, ZEND_STRL("newRetention"), &new_retention);
	SET_LONG(return_value, "oldMaxMessageBytes", info.old_max_message_bytes);
	SET_LONG(return_value, "newMaxMessageBytes", info.new_max_message_bytes);
	SET_LONG(return_value, "oldSegmentBytes", info.old_segment_bytes);
	SET_LONG(return_value, "newSegmentBytes", info.new_segment_bytes);
	SET_LONG(return_value, "removedFiles", info.detach_files);
	SET_LONG(return_value, "removedBytes", info.detach_bytes);
	SET_LONG(return_value, "removedMessages", info.detach_messages);
	SET_BOOL(return_value, "measured", !info.not_hosted);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, update)
{
	topics_alter(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, previewUpdate)
{
	topics_alter(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

static void topics_drop(INTERNAL_FUNCTION_PARAMETERS, bool dry_run)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	rrc_topic_drop_info_t info = {0};
	rrc_status_t rc = rrc_topic_drop(conn, ZSTR_VAL(name), dry_run, &info);

	snprintf(what, sizeof(what), "%s topic %s", dry_run ? "preview the drop of" : "drop",
	         ZSTR_VAL(name));

	/* A dry run is answered by the group of the topic, a drop by the leader of the cluster. */
	if (!ratchet_client_finish(client, rc, what, dry_run ? RATCHET_FINISH_MOVE_ON_BUSY : 0)) {
		RETURN_THROWS();
	}

	object_init_ex(return_value, ratchet_ce_delete_impact);
	SET_LONG(return_value, "topicId", info.topic_id);
	SET_LONG(return_value, "partitions", info.partitions);
	SET_LONG(return_value, "messageCount", info.messages);
	SET_LONG(return_value, "bytes", info.bytes);
	SET_LONG(return_value, "aclRules", info.acl_rules);
	SET_LONG(return_value, "activeConsumers", info.consumers);
	SET_LONG(return_value, "cursors", info.cursors);
	SET_LONG(return_value, "stagedTransactions", info.staged_txns);
	SET_LONG(return_value, "preparedTransactions", info.prepared_txns);

	if (info.group[0] != '\0') {
		SET_STRING(return_value, "deletedGroup", info.group);
	} else {
		SET_NULL(return_value, "deletedGroup");
	}

	SET_LONG(return_value, "deletedGroupBytes", info.group_bytes);
	SET_BOOL(return_value, "measured", !info.not_hosted);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, delete)
{
	topics_drop(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, previewDelete)
{
	topics_drop(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

static void topics_extensions(INTERNAL_FUNCTION_PARAMETERS, bool dry_run)
{
	zval *change;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(change, ratchet_ce_extension_change)
	ZEND_PARSE_PARAMETERS_END();

	zval rv[4];
	zval *name = get(change, ZEND_STRL("topic"), &rv[0]);
	zval *version = get(change, ZEND_STRL("expectedVersion"), &rv[1]);
	zval *enable = get(change, ZEND_STRL("enable"), &rv[2]);
	zval *disable = get(change, ZEND_STRL("disable"), &rv[3]);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	rrc_topic_ext_change_t c = {0};
	const char **enable_names = names_array(enable, &c.enable_count);
	const char **disable_names = names_array(disable, &c.disable_count);

	c.expected_version = (uint32_t) Z_LVAL_P(version);
	c.enable = enable_names;
	c.disable = disable_names;

	char what[WHAT_MAX];
	rrc_topic_ext_info_t info = {0};
	rrc_status_t rc = rrc_topic_ext(conn, Z_STRVAL_P(name), &c, dry_run, &info);

	if (enable_names != NULL) {
		efree(enable_names);
	}

	if (disable_names != NULL) {
		efree(disable_names);
	}

	snprintf(what, sizeof(what), "%s the extensions of topic %s",
	         dry_run ? "preview the change of" : "change", Z_STRVAL_P(name));

	if (!ratchet_client_finish(client, rc, what, RATCHET_FINISH_STALE)) {
		RETURN_THROWS();
	}

	object_init_ex(return_value, ratchet_ce_extension_impact);
	SET_LONG(return_value, "topicId", info.topic_id);
	SET_LONG(return_value, "extensionVersion", info.ext_version);
	SET_LONG(return_value, "added", info.added);
	SET_LONG(return_value, "removed", info.removed);
	SET_LONG(return_value, "enabledCount", info.enabled);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, changeExtensions)
{
	topics_extensions(INTERNAL_FUNCTION_PARAM_PASSTHRU, false);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, previewExtensions)
{
	topics_extensions(INTERNAL_FUNCTION_PARAM_PASSTHRU, true);
}

ZEND_METHOD(RatchetRelay_Admin_Topics, sample)
{
	zend_string *name;
	zend_long budget = 0;
	bool budget_null = true;

	ZEND_PARSE_PARAMETERS_START(1, 2)
		Z_PARAM_PATH_STR(name)
		Z_PARAM_OPTIONAL
		Z_PARAM_LONG_OR_NULL(budget, budget_null)
	ZEND_PARSE_PARAMETERS_END();

	if (!budget_null && (budget < 1 || budget > UINT32_MAX)) {
		zend_argument_value_error(2, "must be from 1 to %u", UINT32_MAX);
		RETURN_THROWS();
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX];
	rrc_sample_t sample = {0};
	rrc_status_t rc = rrc_sample(conn, ZSTR_VAL(name), budget_null ? 0 : (uint32_t) budget, &sample);

	snprintf(what, sizeof(what), "sample topic %s", ZSTR_VAL(name));

	if (!ratchet_client_finish(client, rc, what, RATCHET_FINISH_MOVE_ON_BUSY)) {
		RETURN_THROWS();
	}

	if (!sample.found) {
		rrc_sample_free(&sample);
		RETURN_NULL();
	}

	zval commit_time, id;
	char at[40];
	int at_len = snprintf(at, sizeof(at), "@%" PRIu64 ".%06u", sample.commit_time_us / 1000000u,
	                      (unsigned) (sample.commit_time_us % 1000000u));

	object_init_ex(return_value, ratchet_ce_sampled_message);
	SET_LONG(return_value, "sequence", sample.sequence);

	php_date_instantiate(php_date_get_immutable_ce(), &commit_time);
	php_date_initialize(Z_PHPDATE_P(&commit_time), at, (size_t) at_len, NULL, NULL, 0);
	set_owned(return_value, ZEND_STRL("commitTime"), &commit_time);

	ratchet_message_id_new(&id, sample.message_id);
	set_owned(return_value, ZEND_STRL("messageId"), &id);

	if (sample.value_omitted) {
		SET_NULL(return_value, "value");
	} else {
		SET_STRINGL(return_value, "value", sample.value != NULL ? (const char *) sample.value : "",
		            sample.value_len);
	}

	SET_LONG(return_value, "valueSize", sample.value_size);
	SET_LONG(return_value, "schemaVersion", sample.payload_tag);

	zval headers;

	if (sample.header_count == 0) {
		ZVAL_EMPTY_ARRAY(&headers);
	} else {
		array_init_size(&headers, (uint32_t) sample.header_count);

		for (size_t i = 0; i < sample.header_count; i++) {
			rrc_header_t h;

			/* The index is below header_count: it cannot fail. */
			if (rrc_sample_header(&sample, i, &h) == RRC_OK) {
				ratchet_header_add(Z_ARRVAL(headers), &h);
			}
		}
	}

	set_owned(return_value, ZEND_STRL("headers"), &headers);
	rrc_sample_free(&sample);
}

/* SampledMessage: a value made by hand, whose header values must be strings for header(). */
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, __construct)
{
	ratchet_value_construct(INTERNAL_FUNCTION_PARAM_PASSTHRU);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	zval rv;
	zval *headers = get(ZEND_THIS, ZEND_STRL("headers"), &rv);

	if (headers == NULL) {
		RETURN_THROWS();
	}

	zend_ulong index;
	zend_string *key;
	zval *v;

	ZEND_HASH_FOREACH_KEY_VAL(Z_ARRVAL_P(headers), index, key, v) {
		ZVAL_DEREF(v);

		if (Z_TYPE_P(v) == IS_STRING) {
			continue;
		}

		if (key != NULL) {
			zend_argument_type_error(7, "must have string values, %s given for \"%s\"",
			                         zend_zval_value_name(v), ZSTR_VAL(key));
		} else {
			zend_argument_type_error(7, "must have string values, %s given for \"" ZEND_ULONG_FMT "\"",
			                         zend_zval_value_name(v), index);
		}

		RETURN_THROWS();
	} ZEND_HASH_FOREACH_END();
}

ZEND_METHOD(RatchetRelay_Admin_SampledMessage, header)
{
	zend_string *name;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_STR(name)
	ZEND_PARSE_PARAMETERS_END();

	zval rv;
	zval *headers = get(ZEND_THIS, ZEND_STRL("headers"), &rv);

	if (headers == NULL) {
		RETURN_THROWS();
	}

	zval *value = ratchet_header_find(Z_ARRVAL_P(headers), name);

	if (value == NULL) {
		RETURN_NULL();
	}

	RETURN_COPY(value);
}

/* ACL rules */

/* The rows of an AclChange are lists of four: the operation, the principal, the topic, the bits. */

ZEND_METHOD(RatchetRelay_Admin_AclChange, __construct)
{
	zval *table;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(table, ratchet_ce_acl_table)
	ZEND_PARSE_PARAMETERS_END();

	zval rv;
	zval *version = get(table, ZEND_STRL("version"), &rv);

	if (version == NULL) {
		RETURN_THROWS();
	}

	SET_ZVAL(ZEND_THIS, "expectedVersion", version);
}

/* Check a pattern of a rule. False with a ValueError for arg_num. */
static bool pattern_check(const zend_string *pattern, size_t max, uint32_t arg_num)
{
	if (ZSTR_LEN(pattern) == 0 || ZSTR_LEN(pattern) > max) {
		zend_argument_value_error(arg_num, "must have 1 to %zu bytes", max);
		return false;
	}

	return true;
}

/* Add a row to the change of this. False with an exception. */
static bool acl_change_add(zval *this, zend_long op, zend_string *principal, zend_string *topic,
                           zend_long bits)
{
	zval rv, rows, row;
	zval *old = get(this, ZEND_STRL("rows"), &rv);

	if (old == NULL) {
		return false;
	}

	if (zend_hash_num_elements(Z_ARRVAL_P(old)) >= RRC_ACL_BATCH_MAX) {
		zend_value_error("RatchetRelay\\Admin\\AclChange has at most %u rows",
		                 (unsigned) RRC_ACL_BATCH_MAX);
		return false;
	}

	array_init_size(&row, 4);
	add_next_index_long(&row, op);
	add_next_index_str(&row, zend_string_copy(principal));

	if (topic != NULL) {
		add_next_index_str(&row, zend_string_copy(topic));
	} else {
		add_next_index_stringl(&row, "", 0);
	}

	add_next_index_long(&row, bits);

	ZVAL_ARR(&rows, zend_array_dup(Z_ARRVAL_P(old)));
	add_next_index_zval(&rows, &row);
	set_owned(this, ZEND_STRL("rows"), &rows);

	return !EG(exception);
}

static void acl_change_rule(INTERNAL_FUNCTION_PARAMETERS, zend_long op)
{
	zend_string *principal, *topic;
	zval *actions;
	uint32_t action_count;
	zend_long bits = 0;

	ZEND_PARSE_PARAMETERS_START(3, -1)
		Z_PARAM_PATH_STR(principal)
		Z_PARAM_PATH_STR(topic)
		Z_PARAM_VARIADIC('+', actions, action_count)
	ZEND_PARSE_PARAMETERS_END();

	if (!pattern_check(principal, RRC_ACL_PRINCIPAL_MAX, 1) ||
	    !pattern_check(topic, RRC_ACL_TOPIC_MAX, 2)) {
		RETURN_THROWS();
	}

	for (uint32_t i = 0; i < action_count; i++) {
		if (Z_TYPE(actions[i]) != IS_OBJECT || Z_OBJCE(actions[i]) != ratchet_ce_acl_action) {
			zend_argument_type_error(i + 3, "must be of type RatchetRelay\\Admin\\AclAction, %s given",
			                         zend_zval_value_name(&actions[i]));
			RETURN_THROWS();
		}

		bits |= 1 << case_index(Z_OBJ(actions[i]), action_cases, 4);
	}

	if (!acl_change_add(ZEND_THIS, op, principal, topic, bits)) {
		RETURN_THROWS();
	}

	RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
}

ZEND_METHOD(RatchetRelay_Admin_AclChange, grant)
{
	acl_change_rule(INTERNAL_FUNCTION_PARAM_PASSTHRU, RRC_ACL_ADD);
}

ZEND_METHOD(RatchetRelay_Admin_AclChange, revoke)
{
	acl_change_rule(INTERNAL_FUNCTION_PARAM_PASSTHRU, RRC_ACL_REMOVE);
}

ZEND_METHOD(RatchetRelay_Admin_AclChange, removePrincipal)
{
	zend_string *principal;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_PATH_STR(principal)
	ZEND_PARSE_PARAMETERS_END();

	if (!pattern_check(principal, RRC_ACL_PRINCIPAL_MAX, 1) ||
	    !acl_change_add(ZEND_THIS, RRC_ACL_REMOVE_PRINCIPAL, principal, NULL, 0)) {
		RETURN_THROWS();
	}

	RETURN_OBJ_COPY(Z_OBJ_P(ZEND_THIS));
}

ZEND_METHOD(RatchetRelay_Admin_Acls, list)
{
	zend_string *principal = NULL;

	ZEND_PARSE_PARAMETERS_START(0, 1)
		Z_PARAM_OPTIONAL
		Z_PARAM_PATH_STR_OR_NULL(principal)
	ZEND_PARSE_PARAMETERS_END();

	if (principal != NULL && !pattern_check(principal, RRC_ACL_PRINCIPAL_MAX, 1)) {
		RETURN_THROWS();
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	rrc_acl_rule_t *rules = NULL;
	size_t count = 0;
	uint64_t version = 0;
	rrc_status_t rc =
	    rrc_acl_list(conn, principal != NULL ? ZSTR_VAL(principal) : NULL, &rules, &count, &version);

	if (!ratchet_client_finish(client, rc, "list the ACL rules", 0)) {
		RETURN_THROWS();
	}

	zval list;

	array_init_size(&list, (uint32_t) count);

	for (size_t i = 0; i < count; i++) {
		zval rule, actions;

		object_init_ex(&rule, ratchet_ce_acl_rule);
		SET_STRING(&rule, "principalPattern", rules[i].principal);
		SET_STRING(&rule, "topicPattern", rules[i].topic);
		bits_to_cases(&actions, rules[i].actions, ratchet_ce_acl_action, action_cases, 4);
		set_owned(&rule, ZEND_STRL("actions"), &actions);
		add_next_index_zval(&list, &rule);
	}

	rrc_acl_free(rules);

	object_init_ex(return_value, ratchet_ce_acl_table);
	SET_LONG(return_value, "version", version);
	set_owned(return_value, ZEND_STRL("rules"), &list);
}

ZEND_METHOD(RatchetRelay_Admin_Acls, change)
{
	zval *change;

	ZEND_PARSE_PARAMETERS_START(1, 1)
		Z_PARAM_OBJECT_OF_CLASS(change, ratchet_ce_acl_change)
	ZEND_PARSE_PARAMETERS_END();

	zval rv[2];
	zval *version = get(change, ZEND_STRL("expectedVersion"), &rv[0]);
	zval *list = version != NULL ? get(change, ZEND_STRL("rows"), &rv[1]) : NULL;

	if (list == NULL) {
		RETURN_THROWS();
	}

	uint32_t count = zend_hash_num_elements(Z_ARRVAL_P(list));

	if (count == 0) {
		zend_argument_value_error(1, "must have at least one row");
		RETURN_THROWS();
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	/* The lengths were checked when each row was added. */
	rrc_acl_row_t *rows = safe_emalloc(count, sizeof(rrc_acl_row_t), 0);
	zval *entry;
	uint32_t i = 0;

	ZEND_HASH_FOREACH_VAL(Z_ARRVAL_P(list), entry) {
		HashTable *row = Z_ARRVAL_P(entry);
		zval *principal = zend_hash_index_find(row, 1);
		zval *topic = zend_hash_index_find(row, 2);

		rows[i].op = (uint8_t) Z_LVAL_P(zend_hash_index_find(row, 0));
		snprintf(rows[i].rule.principal, sizeof(rows[i].rule.principal), "%s", Z_STRVAL_P(principal));
		snprintf(rows[i].rule.topic, sizeof(rows[i].rule.topic), "%s", Z_STRVAL_P(topic));
		rows[i].rule.actions = (uint8_t) Z_LVAL_P(zend_hash_index_find(row, 3));
		i++;
	} ZEND_HASH_FOREACH_END();

	rrc_acl_changed_t changed = {0};
	rrc_status_t rc = rrc_acl_change(conn, (uint64_t) Z_LVAL_P(version), rows, count, &changed);

	efree(rows);

	if (!ratchet_client_finish(client, rc, "change the ACL rules", RATCHET_FINISH_STALE)) {
		RETURN_THROWS();
	}

	RETURN_LONG((zend_long) changed.version);
}

/* Extension calls */

ZEND_METHOD(RatchetRelay_Admin_Extensions, call)
{
	zend_string *extension, *op, *topic = NULL, *body = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 4)
		Z_PARAM_PATH_STR(extension)
		Z_PARAM_PATH_STR(op)
		Z_PARAM_OPTIONAL
		Z_PARAM_PATH_STR_OR_NULL(topic)
		Z_PARAM_STR(body)
	ZEND_PARSE_PARAMETERS_END();

	if (ZSTR_LEN(extension) == 0 || ZSTR_LEN(extension) > RRC_EXT_NAME_MAX) {
		zend_argument_value_error(1, "must have 1 to %u bytes", (unsigned) RRC_EXT_NAME_MAX);
		RETURN_THROWS();
	}

	if (ZSTR_LEN(op) == 0 || ZSTR_LEN(op) > RRC_EXT_OP_MAX) {
		zend_argument_value_error(2, "must have 1 to %u bytes", (unsigned) RRC_EXT_OP_MAX);
		RETURN_THROWS();
	}

	if (topic != NULL && ZSTR_LEN(topic) == 0) {
		zend_argument_value_error(3, "must be a topic name, or null for a global op");
		RETURN_THROWS();
	}

	if (body != NULL && ZSTR_LEN(body) > RRC_EXT_BODY_MAX) {
		zend_argument_value_error(4, "must have at most %u bytes", (unsigned) RRC_EXT_BODY_MAX);
		RETURN_THROWS();
	}

	zend_object *client = ratchet_service_client(ZEND_THIS);
	rrc_conn_t *conn = client != NULL ? ratchet_client_acquire(client) : NULL;

	if (conn == NULL) {
		RETURN_THROWS();
	}

	char what[WHAT_MAX + RRC_EXT_NAME_MAX + RRC_EXT_OP_MAX];
	uint8_t *reply = NULL;
	size_t reply_len = 0;
	rrc_ext_result_t result = {0};
	rrc_status_t rc = rrc_ext_call(conn, ZSTR_VAL(extension), ZSTR_VAL(op),
	                               topic != NULL ? ZSTR_VAL(topic) : NULL,
	                               body != NULL ? ZSTR_VAL(body) : NULL,
	                               body != NULL ? ZSTR_LEN(body) : 0, &reply, &reply_len, &result);

	snprintf(what, sizeof(what), "call %s %s%s%s", ZSTR_VAL(extension), ZSTR_VAL(op),
	         topic != NULL ? " on topic " : "", topic != NULL ? ZSTR_VAL(topic) : "");

	if (!ratchet_client_finish(client, rc, what, 0)) {
		RETURN_THROWS();
	}

	object_init_ex(return_value, ratchet_ce_extension_reply);
	SET_LONG(return_value, "code", result.code);
	SET_STRING(return_value, "text", result.code != 0 ? result.text : "");
	SET_STRINGL(return_value, "body", reply != NULL ? (const char *) reply : "", reply_len);

	rrc_ext_free(reply);
}

ZEND_METHOD(RatchetRelay_Admin_Extensions, protobuf)
{
	ZEND_PARSE_PARAMETERS_NONE();

#ifdef HAVE_RATCHET_PROTOBUF
	zend_object *client = ratchet_service_client(ZEND_THIS);

	if (client == NULL) {
		RETURN_THROWS();
	}

	ratchet_service_new(return_value, ratchet_ce_protobuf_schemas, client);
#else
	zend_throw_error(NULL, "The ratchet extension was built without protobuf support: build it "
	                       "with --enable-ratchet-protobuf");
#endif
}

/* The accessors: one method per property */

RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, partitions, "partitions")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, maxMessageBytes, "maxMessageBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, segmentBytes, "segmentBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, retention, "retention")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, encryption, "encryption")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, group, "group")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, isNewGroup, "newGroup")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicOptions, extensions, "extensions")

RATCHET_ACCESSOR(RatchetRelay_Admin_Retention, milliseconds, "milliseconds")
RATCHET_ACCESSOR(RatchetRelay_Admin_Retention, isForever, "forever")
RATCHET_ACCESSOR(RatchetRelay_Admin_Retention, isServerDefault, "serverDefault")

RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, name, "name")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, id, "id")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, group, "group")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, partitions, "partitions")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, maxMessageBytes, "maxMessageBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, segmentBytes, "segmentBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, retention, "retention")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, messageCount, "messageCount")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, isEncrypted, "encrypted")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, settingsVersion, "settingsVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, extensionVersion, "extensionVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicInfo, extensions, "extensions")

RATCHET_ACCESSOR(RatchetRelay_Admin_TopicChange, topic, "topic")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicChange, expectedVersion, "expectedVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicChange, retention, "retention")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicChange, maxMessageBytes, "maxMessageBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_TopicChange, segmentBytes, "segmentBytes")

RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionChange, topic, "topic")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionChange, expectedVersion, "expectedVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionChange, enable, "enable")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionChange, disable, "disable")

RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, topicId, "topicId")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, settingsVersion, "settingsVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, changed, "changed")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, reductions, "reductions")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, oldRetention, "oldRetention")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, newRetention, "newRetention")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, oldMaxMessageBytes, "oldMaxMessageBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, newMaxMessageBytes, "newMaxMessageBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, oldSegmentBytes, "oldSegmentBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, newSegmentBytes, "newSegmentBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, removedFiles, "removedFiles")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, removedBytes, "removedBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, removedMessages, "removedMessages")
RATCHET_ACCESSOR(RatchetRelay_Admin_UpdateImpact, isMeasured, "measured")

RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, topicId, "topicId")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, partitions, "partitions")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, messageCount, "messageCount")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, bytes, "bytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, aclRules, "aclRules")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, activeConsumers, "activeConsumers")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, cursors, "cursors")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, stagedTransactions, "stagedTransactions")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, preparedTransactions, "preparedTransactions")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, deletedGroup, "deletedGroup")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, deletedGroupBytes, "deletedGroupBytes")
RATCHET_ACCESSOR(RatchetRelay_Admin_DeleteImpact, isMeasured, "measured")

RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionImpact, topicId, "topicId")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionImpact, extensionVersion, "extensionVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionImpact, added, "added")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionImpact, removed, "removed")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionImpact, enabledCount, "enabledCount")

RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, sequence, "sequence")
RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, commitTime, "commitTime")
RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, messageId, "messageId")
RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, value, "value")
RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, valueSize, "valueSize")
RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, schemaVersion, "schemaVersion")
RATCHET_ACCESSOR(RatchetRelay_Admin_SampledMessage, headers, "headers")

RATCHET_ACCESSOR(RatchetRelay_Admin_AclTable, version, "version")
RATCHET_ACCESSOR(RatchetRelay_Admin_AclTable, rules, "rules")

RATCHET_ACCESSOR(RatchetRelay_Admin_AclRule, principalPattern, "principalPattern")
RATCHET_ACCESSOR(RatchetRelay_Admin_AclRule, topicPattern, "topicPattern")
RATCHET_ACCESSOR(RatchetRelay_Admin_AclRule, actions, "actions")

RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionReply, code, "code")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionReply, text, "text")
RATCHET_ACCESSOR(RatchetRelay_Admin_ExtensionReply, body, "body")
