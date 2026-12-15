/* The exception classes, and the mapping from a library status to an exception. */

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "Zend/zend_enum.h"
#include "Zend/zend_exceptions.h"
#include "php_ratchet.h"

/* The ErrorCode case of each code of the server, by its number. Index 0 is Unknown. */
static const char *const error_code_cases[] = {
	"Unknown",          "BadRequest",       "Denied",              "TopicExists",
	"NoLeader",         "TooManyConnections", "Busy",              "Internal",
	"AclVersion",       "NotFound",         "Limit",               "UnknownTopic",
	"MessageTooLarge",  "TxnTooLarge",      "TxnAborted",          "TxnUnknown",
	"TxnCommitted",     "UnknownSubscription", "CursorBehindRetention", "TopicDeleted",
	"TopicVersion",     "ConfirmRequired",  "Conflict",            "ExtMissing",
	"ExtUnknownOp",     "ExtFailed",        "NotAccepting",        "MemberExists",
	"NotMember",        "NotCaughtUp",      "MemberIsLeader",      "MemberIdConflict",
	"Forming",          "NotForming",       "SelfNotInList",       "FoundMismatch",
	"MinVotersFloor",   "MinVotersAbove",   "TxnGroups",           "GroupExists",
	"NotVoter",         "NoCandidate",      "Founded",             "Stopping",
};

_Static_assert(sizeof(error_code_cases) / sizeof(error_code_cases[0]) == RRC_SRV_STOPPING + 1,
               "one ErrorCode case per code of rrc_server_error_t");

/* The cases the server marks as worth a retry. */
static const char *const retryable_cases[] = {
	"NoLeader", "Busy", "NotAccepting", "NotCaughtUp", "MemberIsLeader", "Forming", "Founded",
	"Stopping",
};

/* The text of a server error. The library has none yet for the three extension errors. */
static const char *server_error_text(int code)
{
	switch (code) {
		case RRC_SRV_EXT_MISSING:
			return "an extension is not loaded on a node";

		case RRC_SRV_EXT_UNKNOWN_OP:
			return "no such extension or op, or it is not enabled on the topic";

		case RRC_SRV_EXT_FAILED:
			return "an extension of the topic failed on this node";

		default:
			return rrc_server_strerror(code);
	}
}

static zend_object *error_code_case(int code)
{
	size_t count = sizeof(error_code_cases) / sizeof(error_code_cases[0]);
	const char *name = code > 0 && (size_t) code < count ? error_code_cases[code] : "Unknown";

	return zend_enum_get_case_cstr(ratchet_ce_error_code, name);
}

static void exception_set_message(zend_object *obj, zend_string *message)
{
	zval zv;

	ZVAL_STR(&zv, message);
	zend_update_property_ex(zend_ce_exception, obj, ZSTR_KNOWN(ZEND_STR_MESSAGE), &zv);
}

ZEND_METHOD(RatchetRelay_Exception_ConnectionException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_TRUE;
}

ZEND_METHOD(RatchetRelay_Exception_TlsException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_ServerException, __construct)
{
	zend_string *message;
	zval *error_code;
	zend_long raw_code;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(message)
		Z_PARAM_OBJECT_OF_CLASS(error_code, ratchet_ce_error_code)
		Z_PARAM_LONG(raw_code)
	ZEND_PARSE_PARAMETERS_END();

	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property(ratchet_ce_server_exception, this, ZEND_STRL("errorCode"), error_code);
	zend_update_property_long(ratchet_ce_server_exception, this, ZEND_STRL("rawCode"), raw_code);
}

ZEND_METHOD(RatchetRelay_Exception_ServerException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zval rv;
	zval *code = zend_read_property(ratchet_ce_server_exception, Z_OBJ_P(ZEND_THIS),
	                                ZEND_STRL("errorCode"), 0, &rv);

	if (EG(exception)) {
		RETURN_THROWS();
	}

	zend_string *name = Z_STR_P(zend_enum_fetch_case_name(Z_OBJ_P(code)));

	for (size_t i = 0; i < sizeof(retryable_cases) / sizeof(retryable_cases[0]); i++) {
		if (zend_string_equals_cstr(name, retryable_cases[i], strlen(retryable_cases[i]))) {
			RETURN_TRUE;
		}
	}

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_RejectedException, __construct)
{
	zend_string *message, *extension, *text;
	zend_long code;

	ZEND_PARSE_PARAMETERS_START(4, 4)
		Z_PARAM_STR(message)
		Z_PARAM_STR(extension)
		Z_PARAM_LONG(code)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();

	zend_class_entry *ce = ratchet_ce_rejected_exception;
	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property_str(ce, this, ZEND_STRL("extension"), extension);
	zend_update_property_long(ce, this, ZEND_STRL("extensionCode"), code);
	zend_update_property_str(ce, this, ZEND_STRL("text"), text);
}

ZEND_METHOD(RatchetRelay_Exception_RejectedException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_SubscriptionEndedException, __construct)
{
	zend_string *message;
	zval *error_code = NULL;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(message)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(error_code, ratchet_ce_error_code)
	ZEND_PARSE_PARAMETERS_END();

	zend_class_entry *ce = ratchet_ce_subscription_ended_exception;
	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);

	if (error_code == NULL) {
		zend_update_property_null(ce, this, ZEND_STRL("errorCode"));
	} else {
		zend_update_property(ce, this, ZEND_STRL("errorCode"), error_code);
	}
}

ZEND_METHOD(RatchetRelay_Exception_SubscriptionEndedException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

void ratchet_throw_subscription_ended(int server_error, const char *what)
{
	zend_class_entry *ce = ratchet_ce_subscription_ended_exception;

	if (server_error == RRC_SRV_NONE) {
		zend_object *e =
		    zend_throw_exception_ex(ce, 0, "%s: the subscription is closed", what);

		zend_update_property_null(ce, e, ZEND_STRL("errorCode"));
		return;
	}

	zend_object *e = zend_throw_exception_ex(ce, 0, "%s: %s (code %d)", what,
	                                         server_error_text(server_error), server_error);
	zval code;

	ZVAL_OBJ(&code, error_code_case(server_error));
	zend_update_property(ce, e, ZEND_STRL("errorCode"), &code);
}

ZEND_METHOD(RatchetRelay_Exception_StaleVersionException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, __construct)
{
	zend_string *message, *topic_name;
	zend_long topic_id;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(message)
		Z_PARAM_STR(topic_name)
		Z_PARAM_LONG(topic_id)
	ZEND_PARSE_PARAMETERS_END();

	zend_class_entry *ce = ratchet_ce_created_but_not_read_exception;
	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property_str(ce, this, ZEND_STRL("topicName"), topic_name);
	zend_update_property_long(ce, this, ZEND_STRL("topicId"), topic_id);
}

ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_ChangePendingException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_FoundingIncompleteException, __construct)
{
	zend_string *message;
	zval *nodes;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(message)
		Z_PARAM_ARRAY(nodes)
	ZEND_PARSE_PARAMETERS_END();

	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property(ratchet_ce_founding_incomplete_exception, this,
	                     ZEND_STRL("committedNodes"), nodes);
}

ZEND_METHOD(RatchetRelay_Exception_FoundingIncompleteException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_LeaderTransferFailedException, __construct)
{
	zend_string *message, *group;
	zval *leader = NULL;

	ZEND_PARSE_PARAMETERS_START(3, 3)
		Z_PARAM_STR(message)
		Z_PARAM_STR(group)
		Z_PARAM_OBJECT_OF_CLASS_OR_NULL(leader, ratchet_ce_node_info)
	ZEND_PARSE_PARAMETERS_END();

	zend_class_entry *ce = ratchet_ce_leader_transfer_failed_exception;
	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property_str(ce, this, ZEND_STRL("group"), group);

	if (leader == NULL) {
		zend_update_property_null(ce, this, ZEND_STRL("leader"));
	} else {
		zend_update_property(ce, this, ZEND_STRL("leader"), leader);
	}
}

ZEND_METHOD(RatchetRelay_Exception_LeaderTransferFailedException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_TRUE;
}

ZEND_METHOD(RatchetRelay_Exception_NodeHoldsMemberListException, __construct)
{
	zend_string *message;
	zval *node;

	ZEND_PARSE_PARAMETERS_START(2, 2)
		Z_PARAM_STR(message)
		Z_PARAM_OBJECT_OF_CLASS(node, ratchet_ce_node_address)
	ZEND_PARSE_PARAMETERS_END();

	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property(ratchet_ce_node_holds_member_list_exception, this, ZEND_STRL("node"),
	                     node);
}

ZEND_METHOD(RatchetRelay_Exception_NodeHoldsMemberListException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, __construct)
{
	zend_string *message, *extension, *op, *text;
	zend_long code;

	ZEND_PARSE_PARAMETERS_START(5, 5)
		Z_PARAM_STR(message)
		Z_PARAM_STR(extension)
		Z_PARAM_STR(op)
		Z_PARAM_LONG(code)
		Z_PARAM_STR(text)
	ZEND_PARSE_PARAMETERS_END();

	zend_class_entry *ce = ratchet_ce_extension_command_exception;
	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);
	zend_update_property_str(ce, this, ZEND_STRL("extension"), extension);
	zend_update_property_str(ce, this, ZEND_STRL("op"), op);
	zend_update_property_long(ce, this, ZEND_STRL("commandCode"), code);
	zend_update_property_str(ce, this, ZEND_STRL("text"), text);
}

/* Retryable for the codes of rr_protobuf that say so: a conflict (4) and not the leader (7). */
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	zval rv;
	zval *extension = zend_read_property(ratchet_ce_extension_command_exception,
	                                     Z_OBJ_P(ZEND_THIS), ZEND_STRL("extension"), 1, &rv);
	zval rv2;
	zval *code = zend_read_property(ratchet_ce_extension_command_exception, Z_OBJ_P(ZEND_THIS),
	                                ZEND_STRL("commandCode"), 1, &rv2);

	RETURN_BOOL(Z_TYPE_P(extension) == IS_STRING && Z_TYPE_P(code) == IS_LONG &&
	            zend_string_equals_literal(Z_STR_P(extension), "rr_protobuf") &&
	            (Z_LVAL_P(code) == 4 || Z_LVAL_P(code) == 7));
}

ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, __construct)
{
	zend_string *message, *file = NULL, *subject, *reason;
	zend_long line, column;

	ZEND_PARSE_PARAMETERS_START(6, 6)
		Z_PARAM_STR(message)
		Z_PARAM_STR_OR_NULL(file)
		Z_PARAM_LONG(line)
		Z_PARAM_LONG(column)
		Z_PARAM_STR(subject)
		Z_PARAM_STR(reason)
	ZEND_PARSE_PARAMETERS_END();

	zend_class_entry *ce = ratchet_ce_schema_compile_exception;
	zend_object *this = Z_OBJ_P(ZEND_THIS);

	exception_set_message(this, message);

	if (file != NULL) {
		zend_update_property_str(ce, this, ZEND_STRL("sourceFile"), file);
	} else {
		zend_update_property_null(ce, this, ZEND_STRL("sourceFile"));
	}

	zend_update_property_long(ce, this, ZEND_STRL("sourceLine"), line);
	zend_update_property_long(ce, this, ZEND_STRL("sourceColumn"), column);
	zend_update_property_str(ce, this, ZEND_STRL("subject"), subject);
	zend_update_property_str(ce, this, ZEND_STRL("reason"), reason);
}

ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, isRetryable)
{
	ZEND_PARSE_PARAMETERS_NONE();

	RETURN_FALSE;
}

void ratchet_throw_status(rrc_status_t rc, int server_error, const rrc_rejection_t *rejection,
                          const char *what)
{
	switch (rc) {
		case RRC_ERR_TLS:
		case RRC_ERR_IDENTITY:
			zend_throw_exception_ex(ratchet_ce_tls_exception, 0, "%s: %s", what, rrc_strerror(rc));
			return;

		case RRC_ERR_SERVER: {
			zend_object *e = zend_throw_exception_ex(ratchet_ce_server_exception, 0,
			                                         "%s: %s (code %d)", what,
			                                         server_error_text(server_error),
			                                         server_error);
			zval code;

			ZVAL_OBJ(&code, error_code_case(server_error));
			zend_update_property(ratchet_ce_server_exception, e, ZEND_STRL("errorCode"), &code);
			zend_update_property_long(ratchet_ce_server_exception, e, ZEND_STRL("rawCode"),
			                          server_error);
			return;
		}

		case RRC_ERR_REJECTED: {
			static const rrc_rejection_t none = {0};
			const rrc_rejection_t *j = rejection != NULL ? rejection : &none;
			zend_class_entry *ce = ratchet_ce_rejected_exception;
			zend_object *e = zend_throw_exception_ex(
			    ce, 0, "%s: extension %s refused it with code %u%s%s", what, j->ext,
			    (unsigned) j->code, j->text[0] != '\0' ? ": " : "", j->text);

			zend_update_property_string(ce, e, ZEND_STRL("extension"), j->ext);
			zend_update_property_long(ce, e, ZEND_STRL("extensionCode"), j->code);
			zend_update_property_string(ce, e, ZEND_STRL("text"), j->text);
			return;
		}

		case RRC_ERR_NOMEM:
			zend_throw_error(NULL, "%s: out of memory", what);
			return;

		case RRC_ERR_ARG:
			zend_value_error("%s: an argument is not valid", what);
			return;

		default:
			/* IO, TIMEOUT, PROTOCOL, REDIRECTS, and a status this extension does not know. */
			zend_throw_exception_ex(ratchet_ce_connection_exception, 0, "%s: %s", what,
			                        rrc_strerror(rc));
			return;
	}
}

/* The accessors: one method per property */

RATCHET_ACCESSOR(RatchetRelay_Exception_ServerException, errorCode, "errorCode")
RATCHET_ACCESSOR(RatchetRelay_Exception_ServerException, rawCode, "rawCode")

RATCHET_ACCESSOR(RatchetRelay_Exception_SubscriptionEndedException, errorCode, "errorCode")

RATCHET_ACCESSOR(RatchetRelay_Exception_RejectedException, extension, "extension")
RATCHET_ACCESSOR(RatchetRelay_Exception_RejectedException, extensionCode, "extensionCode")
RATCHET_ACCESSOR(RatchetRelay_Exception_RejectedException, text, "text")

RATCHET_ACCESSOR(RatchetRelay_Exception_CreatedButNotReadException, topicName, "topicName")
RATCHET_ACCESSOR(RatchetRelay_Exception_CreatedButNotReadException, topicId, "topicId")

RATCHET_ACCESSOR(RatchetRelay_Exception_FoundingIncompleteException, committedNodes, "committedNodes")

RATCHET_ACCESSOR(RatchetRelay_Exception_LeaderTransferFailedException, group, "group")
RATCHET_ACCESSOR(RatchetRelay_Exception_LeaderTransferFailedException, leader, "leader")

RATCHET_ACCESSOR(RatchetRelay_Exception_NodeHoldsMemberListException, node, "node")

RATCHET_ACCESSOR(RatchetRelay_Exception_ExtensionCommandException, extension, "extension")
RATCHET_ACCESSOR(RatchetRelay_Exception_ExtensionCommandException, op, "op")
RATCHET_ACCESSOR(RatchetRelay_Exception_ExtensionCommandException, commandCode, "commandCode")
RATCHET_ACCESSOR(RatchetRelay_Exception_ExtensionCommandException, text, "text")

RATCHET_ACCESSOR(RatchetRelay_Exception_SchemaCompileException, sourceFile, "sourceFile")
RATCHET_ACCESSOR(RatchetRelay_Exception_SchemaCompileException, sourceLine, "sourceLine")
RATCHET_ACCESSOR(RatchetRelay_Exception_SchemaCompileException, sourceColumn, "sourceColumn")
RATCHET_ACCESSOR(RatchetRelay_Exception_SchemaCompileException, subject, "subject")
RATCHET_ACCESSOR(RatchetRelay_Exception_SchemaCompileException, reason, "reason")
