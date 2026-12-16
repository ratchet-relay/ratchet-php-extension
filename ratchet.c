#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "php.h"
#include "php_ini.h"
#include "ext/standard/info.h"
#include "Zend/zend_exceptions.h"
#include "Zend/zend_interfaces.h"
#include "ext/spl/spl_exceptions.h"
#include "php_ratchet.h"
#include "ratchet_arginfo.h"

#define RATCHET_STR_(x) #x
#define RATCHET_STR(x) RATCHET_STR_(x)

ZEND_DECLARE_MODULE_GLOBALS(ratchet)

zend_class_entry *ratchet_ce_client;
zend_class_entry *ratchet_ce_tls_config;
zend_class_entry *ratchet_ce_node_address;
zend_class_entry *ratchet_ce_server_limits;
zend_class_entry *ratchet_ce_outgoing_message;
zend_class_entry *ratchet_ce_message_id;
zend_class_entry *ratchet_ce_publish_result;
zend_class_entry *ratchet_ce_subscription;
zend_class_entry *ratchet_ce_batch;
zend_class_entry *ratchet_ce_incoming_message;
zend_class_entry *ratchet_ce_seek_position;
zend_class_entry *ratchet_ce_subscribe_options;
zend_class_entry *ratchet_ce_start_position;
zend_class_entry *ratchet_ce_subscription_ended_exception;
zend_class_entry *ratchet_ce_exception;
zend_class_entry *ratchet_ce_connection_exception;
zend_class_entry *ratchet_ce_tls_exception;
zend_class_entry *ratchet_ce_server_exception;
zend_class_entry *ratchet_ce_rejected_exception;
zend_class_entry *ratchet_ce_error_code;
zend_class_entry *ratchet_ce_stale_version_exception;
zend_class_entry *ratchet_ce_created_but_not_read_exception;
zend_class_entry *ratchet_ce_admin;
zend_class_entry *ratchet_ce_topics;
zend_class_entry *ratchet_ce_topic_options;
zend_class_entry *ratchet_ce_encryption;
zend_class_entry *ratchet_ce_retention;
zend_class_entry *ratchet_ce_topic_info;
zend_class_entry *ratchet_ce_topic_change;
zend_class_entry *ratchet_ce_extension_change;
zend_class_entry *ratchet_ce_topic_setting;
zend_class_entry *ratchet_ce_update_impact;
zend_class_entry *ratchet_ce_delete_impact;
zend_class_entry *ratchet_ce_extension_impact;
zend_class_entry *ratchet_ce_sampled_message;
zend_class_entry *ratchet_ce_acls;
zend_class_entry *ratchet_ce_acl_table;
zend_class_entry *ratchet_ce_acl_rule;
zend_class_entry *ratchet_ce_acl_action;
zend_class_entry *ratchet_ce_acl_change;
zend_class_entry *ratchet_ce_extensions;
zend_class_entry *ratchet_ce_extension_reply;
zend_class_entry *ratchet_ce_protobuf_schemas;
zend_class_entry *ratchet_ce_schema_state;
zend_class_entry *ratchet_ce_schema_version;
zend_class_entry *ratchet_ce_protobuf_schema;
zend_class_entry *ratchet_ce_compiled_schema;
zend_class_entry *ratchet_ce_violation_code;
zend_class_entry *ratchet_ce_message_violation;
zend_class_entry *ratchet_ce_extension_command_exception;
zend_class_entry *ratchet_ce_schema_compile_exception;
zend_class_entry *ratchet_ce_cluster;
zend_class_entry *ratchet_ce_nodes;
zend_class_entry *ratchet_ce_wait_for;
zend_class_entry *ratchet_ce_node_info;
zend_class_entry *ratchet_ce_node_health;
zend_class_entry *ratchet_ce_health_state;
zend_class_entry *ratchet_ce_health_reason;
zend_class_entry *ratchet_ce_cluster_health;
zend_class_entry *ratchet_ce_data_groups;
zend_class_entry *ratchet_ce_data_group_info;
zend_class_entry *ratchet_ce_settings;
zend_class_entry *ratchet_ce_setting_result;
zend_class_entry *ratchet_ce_cluster_settings;
zend_class_entry *ratchet_ce_cluster_founder;
zend_class_entry *ratchet_ce_change_pending_exception;
zend_class_entry *ratchet_ce_founding_incomplete_exception;
zend_class_entry *ratchet_ce_leader_transfer_failed_exception;
zend_class_entry *ratchet_ce_node_holds_member_list_exception;

PHP_INI_BEGIN()
	STD_PHP_INI_BOOLEAN("ratchet.persistent", "1", PHP_INI_SYSTEM, OnUpdateBool, persistent,
	                    zend_ratchet_globals, ratchet_globals)
	STD_PHP_INI_ENTRY("ratchet.max_persistent", "-1", PHP_INI_SYSTEM, OnUpdateLong, max_persistent,
	                  zend_ratchet_globals, ratchet_globals)
PHP_INI_END()

static PHP_GINIT_FUNCTION(ratchet)
{
#if defined(ZTS) && defined(COMPILE_DL_RATCHET)
	ZEND_TSRMLS_CACHE_UPDATE();
#endif
	memset(ratchet_globals, 0, sizeof(*ratchet_globals));
	zend_hash_init(&ratchet_globals->pool, 8, NULL, ratchet_pool_list_free, 1);
}

static PHP_GSHUTDOWN_FUNCTION(ratchet)
{
	zend_hash_destroy(&ratchet_globals->pool);
}

static PHP_MINIT_FUNCTION(ratchet)
{
	/* The API of librr_client is unstable until the wire format is frozen: a library of
	   another version than the header may lay out its structs otherwise. Refuse to load
	   rather than read them wrong. */
	uint32_t loaded = rrc_version();

	if (loaded != RRC_VERSION) {
		php_error_docref(NULL, E_CORE_WARNING,
		    "The loaded librr_client is version %u.%u, but the extension was built against "
		    "version %u.%u: rebuild the extension against the library it loads",
		    (unsigned) (loaded >> 16), (unsigned) (loaded & 0xFFFF),
		    (unsigned) RRC_VERSION_MAJOR, (unsigned) RRC_VERSION_MINOR);
		return FAILURE;
	}

	REGISTER_INI_ENTRIES();

	ratchet_ce_client =
	    register_class_RatchetRelay_Client(register_class_RatchetRelay_ClientInterface());
	ratchet_ce_tls_config = register_class_RatchetRelay_TlsConfig();
	ratchet_ce_node_address = register_class_RatchetRelay_NodeAddress(zend_ce_stringable);
	ratchet_ce_server_limits = register_class_RatchetRelay_ServerLimits();
	ratchet_ce_outgoing_message = register_class_RatchetRelay_Messaging_OutgoingMessage();
	ratchet_ce_message_id = register_class_RatchetRelay_Messaging_MessageId(zend_ce_stringable);
	ratchet_ce_publish_result = register_class_RatchetRelay_Messaging_PublishResult();
	ratchet_ce_subscription = register_class_RatchetRelay_Messaging_Subscription();
	ratchet_ce_batch = register_class_RatchetRelay_Messaging_Batch();
	ratchet_ce_incoming_message = register_class_RatchetRelay_Messaging_IncomingMessage();
	ratchet_ce_seek_position = register_class_RatchetRelay_Messaging_SeekPosition();
	ratchet_ce_subscribe_options = register_class_RatchetRelay_Messaging_SubscribeOptions();
	ratchet_ce_start_position = register_class_RatchetRelay_Messaging_StartPosition();
	ratchet_ce_exception =
	    register_class_RatchetRelay_Exception_RatchetException(spl_ce_RuntimeException);
	ratchet_ce_connection_exception =
	    register_class_RatchetRelay_Exception_ConnectionException(ratchet_ce_exception);
	ratchet_ce_tls_exception =
	    register_class_RatchetRelay_Exception_TlsException(ratchet_ce_exception);
	ratchet_ce_error_code = register_class_RatchetRelay_Exception_ErrorCode();
	ratchet_ce_server_exception =
	    register_class_RatchetRelay_Exception_ServerException(ratchet_ce_exception);
	ratchet_ce_rejected_exception =
	    register_class_RatchetRelay_Exception_RejectedException(ratchet_ce_exception);

	ratchet_ce_subscription_ended_exception =
	    register_class_RatchetRelay_Exception_SubscriptionEndedException(ratchet_ce_exception);
	ratchet_ce_stale_version_exception =
	    register_class_RatchetRelay_Exception_StaleVersionException(ratchet_ce_exception);
	ratchet_ce_created_but_not_read_exception =
	    register_class_RatchetRelay_Exception_CreatedButNotReadException(ratchet_ce_exception);

	ratchet_ce_encryption = register_class_RatchetRelay_Admin_Encryption();
	ratchet_ce_topic_setting = register_class_RatchetRelay_Admin_TopicSetting();
	ratchet_ce_acl_action = register_class_RatchetRelay_Admin_AclAction();
	ratchet_ce_admin = register_class_RatchetRelay_Admin_Admin(
	    register_class_RatchetRelay_Admin_AdminInterface());
	ratchet_ce_topics = register_class_RatchetRelay_Admin_Topics(
	    register_class_RatchetRelay_Admin_TopicsInterface());
	ratchet_ce_topic_options = register_class_RatchetRelay_Admin_TopicOptions();
	ratchet_ce_retention = register_class_RatchetRelay_Admin_Retention();
	ratchet_ce_topic_info = register_class_RatchetRelay_Admin_TopicInfo();
	ratchet_ce_topic_change = register_class_RatchetRelay_Admin_TopicChange();
	ratchet_ce_extension_change = register_class_RatchetRelay_Admin_ExtensionChange();
	ratchet_ce_update_impact = register_class_RatchetRelay_Admin_UpdateImpact();
	ratchet_ce_delete_impact = register_class_RatchetRelay_Admin_DeleteImpact();
	ratchet_ce_extension_impact = register_class_RatchetRelay_Admin_ExtensionImpact();
	ratchet_ce_sampled_message = register_class_RatchetRelay_Admin_SampledMessage();
	ratchet_ce_acls = register_class_RatchetRelay_Admin_Acls(
	    register_class_RatchetRelay_Admin_AclsInterface());
	ratchet_ce_acl_table = register_class_RatchetRelay_Admin_AclTable();
	ratchet_ce_acl_rule = register_class_RatchetRelay_Admin_AclRule();
	ratchet_ce_acl_change = register_class_RatchetRelay_Admin_AclChange();
	ratchet_ce_extensions = register_class_RatchetRelay_Admin_Extensions(
	    register_class_RatchetRelay_Admin_ExtensionsInterface());
	ratchet_ce_extension_reply = register_class_RatchetRelay_Admin_ExtensionReply();

	ratchet_ce_change_pending_exception =
	    register_class_RatchetRelay_Exception_ChangePendingException(ratchet_ce_exception);
	ratchet_ce_founding_incomplete_exception =
	    register_class_RatchetRelay_Exception_FoundingIncompleteException(ratchet_ce_exception);
	ratchet_ce_leader_transfer_failed_exception =
	    register_class_RatchetRelay_Exception_LeaderTransferFailedException(ratchet_ce_exception);
	ratchet_ce_node_holds_member_list_exception =
	    register_class_RatchetRelay_Exception_NodeHoldsMemberListException(ratchet_ce_exception);

	ratchet_ce_extension_command_exception =
	    register_class_RatchetRelay_Exception_ExtensionCommandException(ratchet_ce_exception);
	ratchet_ce_schema_compile_exception =
	    register_class_RatchetRelay_Exception_SchemaCompileException(ratchet_ce_exception);

	ratchet_ce_schema_state = register_class_RatchetRelay_Extension_Protobuf_SchemaState();
	ratchet_ce_violation_code = register_class_RatchetRelay_Extension_Protobuf_ViolationCode();
	/* The interface and the values are in every build; the two classes that use
	   librr_protobuf only with --enable-ratchet-protobuf. */
	zend_class_entry *schemas_interface =
	    register_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface();

	ratchet_ce_schema_version = register_class_RatchetRelay_Extension_Protobuf_SchemaVersion();
	ratchet_ce_protobuf_schema = register_class_RatchetRelay_Extension_Protobuf_ProtobufSchema();
	ratchet_ce_message_violation =
	    register_class_RatchetRelay_Extension_Protobuf_MessageViolation();
#ifdef HAVE_RATCHET_PROTOBUF
	ratchet_ce_protobuf_schemas =
	    register_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas(schemas_interface);
	ratchet_ce_compiled_schema = register_class_RatchetRelay_Extension_Protobuf_CompiledSchema();
	ratchet_protobuf_minit();
#else
	(void) schemas_interface;
#endif

	ratchet_ce_wait_for = register_class_RatchetRelay_Cluster_WaitFor();
	ratchet_ce_health_state = register_class_RatchetRelay_Cluster_HealthState();
	ratchet_ce_health_reason = register_class_RatchetRelay_Cluster_HealthReason();
	ratchet_ce_cluster = register_class_RatchetRelay_Cluster_Cluster(
	    register_class_RatchetRelay_Cluster_ClusterInterface());
	ratchet_ce_nodes = register_class_RatchetRelay_Cluster_Nodes(
	    register_class_RatchetRelay_Cluster_NodesInterface());
	ratchet_ce_node_info = register_class_RatchetRelay_Cluster_NodeInfo();
	ratchet_ce_node_health = register_class_RatchetRelay_Cluster_NodeHealth();
	ratchet_ce_cluster_health = register_class_RatchetRelay_Cluster_ClusterHealth();
	ratchet_ce_data_groups = register_class_RatchetRelay_Cluster_DataGroups(
	    register_class_RatchetRelay_Cluster_DataGroupsInterface());
	ratchet_ce_data_group_info = register_class_RatchetRelay_Cluster_DataGroupInfo();
	ratchet_ce_settings = register_class_RatchetRelay_Cluster_Settings(
	    register_class_RatchetRelay_Cluster_SettingsInterface());
	ratchet_ce_setting_result = register_class_RatchetRelay_Cluster_SettingResult();
	ratchet_ce_cluster_settings = register_class_RatchetRelay_Cluster_ClusterSettings();
	ratchet_ce_cluster_founder = register_class_RatchetRelay_Cluster_ClusterFounder();

	ratchet_client_minit();
	ratchet_message_id_minit();
	ratchet_consumer_minit();

	return SUCCESS;
}

static PHP_MSHUTDOWN_FUNCTION(ratchet)
{
	UNREGISTER_INI_ENTRIES();
	return SUCCESS;
}

static PHP_MINFO_FUNCTION(ratchet)
{
	char idle[32];
	char library[32];
	uint32_t loaded = rrc_version();

	snprintf(idle, sizeof(idle), ZEND_LONG_FMT, RATCHET_G(pool_count));
	snprintf(library, sizeof(library), "%u.%u", (unsigned) (loaded >> 16),
	    (unsigned) (loaded & 0xFFFF));

	php_info_print_table_start();
	php_info_print_table_row(2, "Ratchet client", "enabled");
	php_info_print_table_row(2, "Extension version", PHP_RATCHET_VERSION);
	php_info_print_table_row(2, "librr_client headers",
	    RATCHET_STR(RRC_VERSION_MAJOR) "." RATCHET_STR(RRC_VERSION_MINOR));
	php_info_print_table_row(2, "librr_client library", library);
	php_info_print_table_row(2, "Idle persistent connections", idle);
	php_info_print_table_end();

	DISPLAY_INI_ENTRIES();
}

static const zend_module_dep ratchet_deps[] = {
	ZEND_MOD_REQUIRED("date")
	ZEND_MOD_REQUIRED("hash")
	ZEND_MOD_REQUIRED("random")
	ZEND_MOD_REQUIRED("spl")
	ZEND_MOD_END
};

zend_module_entry ratchet_module_entry = {
	STANDARD_MODULE_HEADER_EX,
	NULL,
	ratchet_deps,
	"ratchet",
	NULL, /* functions: the extension has classes only */
	PHP_MINIT(ratchet),
	PHP_MSHUTDOWN(ratchet),
	NULL, /* RINIT */
	NULL, /* RSHUTDOWN */
	PHP_MINFO(ratchet),
	PHP_RATCHET_VERSION,
	PHP_MODULE_GLOBALS(ratchet),
	PHP_GINIT(ratchet),
	PHP_GSHUTDOWN(ratchet),
	NULL,
	STANDARD_MODULE_PROPERTIES_EX,
};

#ifdef COMPILE_DL_RATCHET
#ifdef ZTS
ZEND_TSRMLS_CACHE_DEFINE()
#endif
ZEND_GET_MODULE(ratchet)
#endif
