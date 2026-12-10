/* This is a generated file, edit ratchet.stub.php instead.
 * Stub hash: 852ec6e82d0ad470dabceabaee07ad1e19b98dfd */

#include "zend_enum.h"

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_send, 0, 2, RatchetRelay\\Messaging\\PublishResult, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, message, RatchetRelay\\Messaging\\Message, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_serverLimits, 0, 0, RatchetRelay\\ServerLimits, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_admin, 0, 0, RatchetRelay\\Admin\\AdminInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_close, 0, 0, IS_VOID, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Client___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, nodes, IS_ARRAY, 0)
	ZEND_ARG_OBJ_INFO(0, tls, RatchetRelay\\TlsConfig, 0)
	ZEND_ARG_TYPE_INFO(0, serverIdentity, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "10000")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxRedirects, IS_LONG, 0, "5")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, persistent, _IS_BOOL, 0, "true")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Client_send arginfo_class_RatchetRelay_ClientInterface_send

#define arginfo_class_RatchetRelay_Client_serverLimits arginfo_class_RatchetRelay_ClientInterface_serverLimits

#define arginfo_class_RatchetRelay_Client_admin arginfo_class_RatchetRelay_ClientInterface_admin

#define arginfo_class_RatchetRelay_Client_close arginfo_class_RatchetRelay_ClientInterface_close

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_TlsConfig___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, certFile, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, keyFile, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, caFile, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_NodeAddress___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, host, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, port, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_NodeAddress_parse, 0, 1, RatchetRelay\\\116odeAddress, 0)
	ZEND_ARG_TYPE_INFO(0, hostPort, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_NodeAddress___toString, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_ServerLimits___construct, 0, 0, 5)
	ZEND_ARG_TYPE_INFO(0, maxMessageBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, maxFrameBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, transactionMaxBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, transactionMaxMessages, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, transactionTimeoutMs, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Messaging_Message___construct, 0, 0, 2)
	ZEND_ARG_OBJ_INFO(0, id, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_random, 0, 0, RatchetRelay\\Messaging\\MessageId, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_from, 0, 0, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, parts, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_fromBytes, 0, 1, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_fromUuid, 0, 1, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, uuid, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_MessageId_toBytes arginfo_class_RatchetRelay_NodeAddress___toString

#define arginfo_class_RatchetRelay_Messaging_MessageId_toUuid arginfo_class_RatchetRelay_NodeAddress___toString

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_equals, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, other, RatchetRelay\\Messaging\\MessageId, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_MessageId___toString arginfo_class_RatchetRelay_NodeAddress___toString

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_AdminInterface_topics, 0, 0, RatchetRelay\\Admin\\TopicsInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_AdminInterface_acls, 0, 0, RatchetRelay\\Admin\\AclsInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_AdminInterface_extensions, 0, 0, RatchetRelay\\Admin\\ExtensionsInterface, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Admin___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Admin_Admin_topics arginfo_class_RatchetRelay_Admin_AdminInterface_topics

#define arginfo_class_RatchetRelay_Admin_Admin_acls arginfo_class_RatchetRelay_Admin_AdminInterface_acls

#define arginfo_class_RatchetRelay_Admin_Admin_extensions arginfo_class_RatchetRelay_Admin_AdminInterface_extensions

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_create, 0, 1, RatchetRelay\\Admin\\TopicInfo, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, options, RatchetRelay\\Admin\\TopicOptions, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_get, 0, 1, RatchetRelay\\Admin\\TopicInfo, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_list, 0, 0, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, pattern, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_alter, 0, 1, RatchetRelay\\Admin\\AlterImpact, 0)
	ZEND_ARG_OBJ_INFO(0, change, RatchetRelay\\Admin\\TopicChange, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicsInterface_previewAlter arginfo_class_RatchetRelay_Admin_TopicsInterface_alter

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_drop, 0, 1, RatchetRelay\\Admin\\DropImpact, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicsInterface_previewDrop arginfo_class_RatchetRelay_Admin_TopicsInterface_drop

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions, 0, 1, RatchetRelay\\Admin\\ExtensionImpact, 0)
	ZEND_ARG_OBJ_INFO(0, change, RatchetRelay\\Admin\\ExtensionChange, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicsInterface_previewExtensions arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_sample, 0, 1, RatchetRelay\\Admin\\SampledMessage, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, budgetBytes, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Topics___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Admin_Topics_create arginfo_class_RatchetRelay_Admin_TopicsInterface_create

#define arginfo_class_RatchetRelay_Admin_Topics_get arginfo_class_RatchetRelay_Admin_TopicsInterface_get

#define arginfo_class_RatchetRelay_Admin_Topics_list arginfo_class_RatchetRelay_Admin_TopicsInterface_list

#define arginfo_class_RatchetRelay_Admin_Topics_alter arginfo_class_RatchetRelay_Admin_TopicsInterface_alter

#define arginfo_class_RatchetRelay_Admin_Topics_previewAlter arginfo_class_RatchetRelay_Admin_TopicsInterface_alter

#define arginfo_class_RatchetRelay_Admin_Topics_drop arginfo_class_RatchetRelay_Admin_TopicsInterface_drop

#define arginfo_class_RatchetRelay_Admin_Topics_previewDrop arginfo_class_RatchetRelay_Admin_TopicsInterface_drop

#define arginfo_class_RatchetRelay_Admin_Topics_changeExtensions arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions

#define arginfo_class_RatchetRelay_Admin_Topics_previewExtensions arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions

#define arginfo_class_RatchetRelay_Admin_Topics_sample arginfo_class_RatchetRelay_Admin_TopicsInterface_sample

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicOptions___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, partitions, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxMessageBytes, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, segmentBytes, IS_LONG, 1, "null")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, retention, RatchetRelay\\Admin\\Retention, 1, "null")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, encryption, RatchetRelay\\Admin\\Encryption, 0, "RatchetRelay\\Admin\\Encryption::ServerDefault")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, group, IS_STRING, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, createGroup, _IS_BOOL, 0, "false")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, extensions, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Retention___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_Retention_ofMillis, 0, 1, RatchetRelay\\Admin\\Retention, 0)
	ZEND_ARG_TYPE_INFO(0, milliseconds, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_Retention_forever, 0, 0, RatchetRelay\\Admin\\Retention, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Retention_serverDefault arginfo_class_RatchetRelay_Admin_Retention_forever

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicInfo___construct, 0, 0, 12)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, group, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, partitions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, maxMessageBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, segmentBytes, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, retention, RatchetRelay\\Admin\\Retention, 0)
	ZEND_ARG_TYPE_INFO(0, messageCount, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, encrypted, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, settingsVersion, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extensionVersion, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extensions, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicChange___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, topic, RatchetRelay\\Admin\\TopicInfo, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, retention, RatchetRelay\\Admin\\Retention, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxMessageBytes, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, segmentBytes, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionChange___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, topic, RatchetRelay\\Admin\\TopicInfo, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, enable, IS_ARRAY, 0, "[]")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, disable, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_AlterImpact___construct, 0, 0, 14)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, settingsVersion, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, changed, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, reductions, IS_ARRAY, 0)
	ZEND_ARG_OBJ_INFO(0, oldRetention, RatchetRelay\\Admin\\Retention, 0)
	ZEND_ARG_OBJ_INFO(0, newRetention, RatchetRelay\\Admin\\Retention, 0)
	ZEND_ARG_TYPE_INFO(0, oldMaxMessageBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, newMaxMessageBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, oldSegmentBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, newSegmentBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, removedFiles, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, removedBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, removedMessages, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, measured, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_DropImpact___construct, 0, 0, 12)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, partitions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, messageCount, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, aclRules, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, activeConsumers, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cursors, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stagedTransactions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, preparedTransactions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, droppedGroup, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, droppedGroupBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, measured, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionImpact___construct, 0, 0, 5)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extensionVersion, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, added, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, removed, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, enabledCount, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_SampledMessage___construct, 0, 0, 6)
	ZEND_ARG_TYPE_INFO(0, sequence, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, commitTime, DateTimeImmutable, 0)
	ZEND_ARG_OBJ_INFO(0, messageId, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, valueSize, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, schemaVersion, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_AclsInterface_list, 0, 0, RatchetRelay\\Admin\\AclTable, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, principal, IS_STRING, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Admin_AclsInterface_change, 0, 1, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, change, RatchetRelay\\Admin\\AclChange, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Acls___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Admin_Acls_list arginfo_class_RatchetRelay_Admin_AclsInterface_list

#define arginfo_class_RatchetRelay_Admin_Acls_change arginfo_class_RatchetRelay_Admin_AclsInterface_change

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_AclTable___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, rules, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_AclRule___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, principalPattern, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topicPattern, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, actions, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_AclChange___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, table, RatchetRelay\\Admin\\AclTable, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_AclChange_grant, 0, 2, RatchetRelay\\Admin\\AclChange, 0)
	ZEND_ARG_TYPE_INFO(0, principal, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_VARIADIC_OBJ_INFO(0, actions, RatchetRelay\\Admin\\AclAction, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_AclChange_revoke arginfo_class_RatchetRelay_Admin_AclChange_grant

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_AclChange_removePrincipal, 0, 1, RatchetRelay\\Admin\\AclChange, 0)
	ZEND_ARG_TYPE_INFO(0, principal, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionsInterface_call, 0, 2, RatchetRelay\\Admin\\ExtensionReply, 0)
	ZEND_ARG_TYPE_INFO(0, extension, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, op, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, topic, IS_STRING, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, body, IS_STRING, 0, "\'\'")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Extensions___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Admin_Extensions_call arginfo_class_RatchetRelay_Admin_ExtensionsInterface_call

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionReply___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, body, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_ConnectionException_isRetryable arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable

#define arginfo_class_RatchetRelay_Exception_TlsException_isRetryable arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_ServerException___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, errorCode, RatchetRelay\\Exception\\ErrorCode, 0)
	ZEND_ARG_TYPE_INFO(0, rawCode, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_ServerException_isRetryable arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_RejectedException___construct, 0, 0, 4)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, extension, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, extensionCode, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_RejectedException_isRetryable arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable

#define arginfo_class_RatchetRelay_Exception_StaleVersionException_isRetryable arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_CreatedButNotReadException___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topicName, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_isRetryable arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable

ZEND_METHOD(RatchetRelay_Client, __construct);
ZEND_METHOD(RatchetRelay_Client, send);
ZEND_METHOD(RatchetRelay_Client, serverLimits);
ZEND_METHOD(RatchetRelay_Client, admin);
ZEND_METHOD(RatchetRelay_Client, close);
ZEND_METHOD(RatchetRelay_TlsConfig, __construct);
ZEND_METHOD(RatchetRelay_NodeAddress, __construct);
ZEND_METHOD(RatchetRelay_NodeAddress, parse);
ZEND_METHOD(RatchetRelay_NodeAddress, __toString);
ZEND_METHOD(RatchetRelay_ServerLimits, __construct);
ZEND_METHOD(RatchetRelay_Messaging_Message, __construct);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, __construct);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, random);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, from);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromBytes);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromUuid);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, toBytes);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, toUuid);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, equals);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, __toString);
ZEND_METHOD(RatchetRelay_Admin_Admin, __construct);
ZEND_METHOD(RatchetRelay_Admin_Admin, topics);
ZEND_METHOD(RatchetRelay_Admin_Admin, acls);
ZEND_METHOD(RatchetRelay_Admin_Admin, extensions);
ZEND_METHOD(RatchetRelay_Admin_Topics, __construct);
ZEND_METHOD(RatchetRelay_Admin_Topics, create);
ZEND_METHOD(RatchetRelay_Admin_Topics, get);
ZEND_METHOD(RatchetRelay_Admin_Topics, list);
ZEND_METHOD(RatchetRelay_Admin_Topics, alter);
ZEND_METHOD(RatchetRelay_Admin_Topics, previewAlter);
ZEND_METHOD(RatchetRelay_Admin_Topics, drop);
ZEND_METHOD(RatchetRelay_Admin_Topics, previewDrop);
ZEND_METHOD(RatchetRelay_Admin_Topics, changeExtensions);
ZEND_METHOD(RatchetRelay_Admin_Topics, previewExtensions);
ZEND_METHOD(RatchetRelay_Admin_Topics, sample);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, __construct);
ZEND_METHOD(RatchetRelay_Admin_Retention, __construct);
ZEND_METHOD(RatchetRelay_Admin_Retention, ofMillis);
ZEND_METHOD(RatchetRelay_Admin_Retention, forever);
ZEND_METHOD(RatchetRelay_Admin_Retention, serverDefault);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, __construct);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, __construct);
ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, __construct);
ZEND_METHOD(RatchetRelay_Admin_AlterImpact, __construct);
ZEND_METHOD(RatchetRelay_Admin_DropImpact, __construct);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, __construct);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, __construct);
ZEND_METHOD(RatchetRelay_Admin_Acls, __construct);
ZEND_METHOD(RatchetRelay_Admin_Acls, list);
ZEND_METHOD(RatchetRelay_Admin_Acls, change);
ZEND_METHOD(RatchetRelay_Admin_AclTable, __construct);
ZEND_METHOD(RatchetRelay_Admin_AclRule, __construct);
ZEND_METHOD(RatchetRelay_Admin_AclChange, __construct);
ZEND_METHOD(RatchetRelay_Admin_AclChange, grant);
ZEND_METHOD(RatchetRelay_Admin_AclChange, revoke);
ZEND_METHOD(RatchetRelay_Admin_AclChange, removePrincipal);
ZEND_METHOD(RatchetRelay_Admin_Extensions, __construct);
ZEND_METHOD(RatchetRelay_Admin_Extensions, call);
ZEND_METHOD(RatchetRelay_Admin_ExtensionReply, __construct);
ZEND_METHOD(RatchetRelay_Exception_ConnectionException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_TlsException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_ServerException, __construct);
ZEND_METHOD(RatchetRelay_Exception_ServerException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, __construct);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_StaleVersionException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, __construct);
ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, isRetryable);

static const zend_function_entry class_RatchetRelay_ClientInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("send", NULL, arginfo_class_RatchetRelay_ClientInterface_send, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("serverLimits", NULL, arginfo_class_RatchetRelay_ClientInterface_serverLimits, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("admin", NULL, arginfo_class_RatchetRelay_ClientInterface_admin, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("close", NULL, arginfo_class_RatchetRelay_ClientInterface_close, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Client_methods[] = {
	ZEND_ME(RatchetRelay_Client, __construct, arginfo_class_RatchetRelay_Client___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, send, arginfo_class_RatchetRelay_Client_send, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, serverLimits, arginfo_class_RatchetRelay_Client_serverLimits, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, admin, arginfo_class_RatchetRelay_Client_admin, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, close, arginfo_class_RatchetRelay_Client_close, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_TlsConfig_methods[] = {
	ZEND_ME(RatchetRelay_TlsConfig, __construct, arginfo_class_RatchetRelay_TlsConfig___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_NodeAddress_methods[] = {
	ZEND_ME(RatchetRelay_NodeAddress, __construct, arginfo_class_RatchetRelay_NodeAddress___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_NodeAddress, parse, arginfo_class_RatchetRelay_NodeAddress_parse, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_NodeAddress, __toString, arginfo_class_RatchetRelay_NodeAddress___toString, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_ServerLimits_methods[] = {
	ZEND_ME(RatchetRelay_ServerLimits, __construct, arginfo_class_RatchetRelay_ServerLimits___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_Message_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_Message, __construct, arginfo_class_RatchetRelay_Messaging_Message___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_MessageId_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_MessageId, __construct, arginfo_class_RatchetRelay_Messaging_MessageId___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Messaging_MessageId, random, arginfo_class_RatchetRelay_Messaging_MessageId_random, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, from, arginfo_class_RatchetRelay_Messaging_MessageId_from, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, fromBytes, arginfo_class_RatchetRelay_Messaging_MessageId_fromBytes, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, fromUuid, arginfo_class_RatchetRelay_Messaging_MessageId_fromUuid, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, toBytes, arginfo_class_RatchetRelay_Messaging_MessageId_toBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, toUuid, arginfo_class_RatchetRelay_Messaging_MessageId_toUuid, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, equals, arginfo_class_RatchetRelay_Messaging_MessageId_equals, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, __toString, arginfo_class_RatchetRelay_Messaging_MessageId___toString, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AdminInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("topics", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_topics, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("acls", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_acls, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("extensions", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_extensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Admin_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Admin, __construct, arginfo_class_RatchetRelay_Admin_Admin___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Admin, topics, arginfo_class_RatchetRelay_Admin_Admin_topics, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Admin, acls, arginfo_class_RatchetRelay_Admin_Admin_acls, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Admin, extensions, arginfo_class_RatchetRelay_Admin_Admin_extensions, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicsInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("create", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_create, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("alter", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_alter, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("previewAlter", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewAlter, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("drop", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_drop, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("previewDrop", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewDrop, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("changeExtensions", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("previewExtensions", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewExtensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("sample", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_sample, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Topics_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Topics, __construct, arginfo_class_RatchetRelay_Admin_Topics___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Topics, create, arginfo_class_RatchetRelay_Admin_Topics_create, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, get, arginfo_class_RatchetRelay_Admin_Topics_get, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, list, arginfo_class_RatchetRelay_Admin_Topics_list, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, alter, arginfo_class_RatchetRelay_Admin_Topics_alter, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, previewAlter, arginfo_class_RatchetRelay_Admin_Topics_previewAlter, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, drop, arginfo_class_RatchetRelay_Admin_Topics_drop, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, previewDrop, arginfo_class_RatchetRelay_Admin_Topics_previewDrop, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, changeExtensions, arginfo_class_RatchetRelay_Admin_Topics_changeExtensions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, previewExtensions, arginfo_class_RatchetRelay_Admin_Topics_previewExtensions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, sample, arginfo_class_RatchetRelay_Admin_Topics_sample, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicOptions_methods[] = {
	ZEND_ME(RatchetRelay_Admin_TopicOptions, __construct, arginfo_class_RatchetRelay_Admin_TopicOptions___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Retention_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Retention, __construct, arginfo_class_RatchetRelay_Admin_Retention___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Retention, ofMillis, arginfo_class_RatchetRelay_Admin_Retention_ofMillis, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Admin_Retention, forever, arginfo_class_RatchetRelay_Admin_Retention_forever, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Admin_Retention, serverDefault, arginfo_class_RatchetRelay_Admin_Retention_serverDefault, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicInfo_methods[] = {
	ZEND_ME(RatchetRelay_Admin_TopicInfo, __construct, arginfo_class_RatchetRelay_Admin_TopicInfo___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicChange_methods[] = {
	ZEND_ME(RatchetRelay_Admin_TopicChange, __construct, arginfo_class_RatchetRelay_Admin_TopicChange___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionChange_methods[] = {
	ZEND_ME(RatchetRelay_Admin_ExtensionChange, __construct, arginfo_class_RatchetRelay_Admin_ExtensionChange___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AlterImpact_methods[] = {
	ZEND_ME(RatchetRelay_Admin_AlterImpact, __construct, arginfo_class_RatchetRelay_Admin_AlterImpact___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_DropImpact_methods[] = {
	ZEND_ME(RatchetRelay_Admin_DropImpact, __construct, arginfo_class_RatchetRelay_Admin_DropImpact___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionImpact_methods[] = {
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, __construct, arginfo_class_RatchetRelay_Admin_ExtensionImpact___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_SampledMessage_methods[] = {
	ZEND_ME(RatchetRelay_Admin_SampledMessage, __construct, arginfo_class_RatchetRelay_Admin_SampledMessage___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AclsInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Admin_AclsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("change", NULL, arginfo_class_RatchetRelay_Admin_AclsInterface_change, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Acls_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Acls, __construct, arginfo_class_RatchetRelay_Admin_Acls___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Acls, list, arginfo_class_RatchetRelay_Admin_Acls_list, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Acls, change, arginfo_class_RatchetRelay_Admin_Acls_change, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AclTable_methods[] = {
	ZEND_ME(RatchetRelay_Admin_AclTable, __construct, arginfo_class_RatchetRelay_Admin_AclTable___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AclRule_methods[] = {
	ZEND_ME(RatchetRelay_Admin_AclRule, __construct, arginfo_class_RatchetRelay_Admin_AclRule___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AclChange_methods[] = {
	ZEND_ME(RatchetRelay_Admin_AclChange, __construct, arginfo_class_RatchetRelay_Admin_AclChange___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclChange, grant, arginfo_class_RatchetRelay_Admin_AclChange_grant, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclChange, revoke, arginfo_class_RatchetRelay_Admin_AclChange_revoke, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclChange, removePrincipal, arginfo_class_RatchetRelay_Admin_AclChange_removePrincipal, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionsInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("call", NULL, arginfo_class_RatchetRelay_Admin_ExtensionsInterface_call, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Extensions_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Extensions, __construct, arginfo_class_RatchetRelay_Admin_Extensions___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Extensions, call, arginfo_class_RatchetRelay_Admin_Extensions_call, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionReply_methods[] = {
	ZEND_ME(RatchetRelay_Admin_ExtensionReply, __construct, arginfo_class_RatchetRelay_Admin_ExtensionReply___construct, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_RatchetException_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("isRetryable", NULL, arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_ConnectionException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_ConnectionException, isRetryable, arginfo_class_RatchetRelay_Exception_ConnectionException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_TlsException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_TlsException, isRetryable, arginfo_class_RatchetRelay_Exception_TlsException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_ServerException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_ServerException, __construct, arginfo_class_RatchetRelay_Exception_ServerException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ServerException, isRetryable, arginfo_class_RatchetRelay_Exception_ServerException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_RejectedException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_RejectedException, __construct, arginfo_class_RatchetRelay_Exception_RejectedException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_RejectedException, isRetryable, arginfo_class_RatchetRelay_Exception_RejectedException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_StaleVersionException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_StaleVersionException, isRetryable, arginfo_class_RatchetRelay_Exception_StaleVersionException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_CreatedButNotReadException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_CreatedButNotReadException, __construct, arginfo_class_RatchetRelay_Exception_CreatedButNotReadException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_CreatedButNotReadException, isRetryable, arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static zend_class_entry *register_class_RatchetRelay_ClientInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay", "ClientInterface", class_RatchetRelay_ClientInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Client(zend_class_entry *class_entry_RatchetRelay_ClientInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay", "Client", class_RatchetRelay_Client_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_ClientInterface);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_TlsConfig(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay", "TlsConfig", class_RatchetRelay_TlsConfig_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_certFile_default_value;
	ZVAL_UNDEF(&property_certFile_default_value);
	zend_string *property_certFile_name = zend_string_init("certFile", sizeof("certFile") - 1, true);
	zend_declare_typed_property(class_entry, property_certFile_name, &property_certFile_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_certFile_name, true);

	zval property_keyFile_default_value;
	ZVAL_UNDEF(&property_keyFile_default_value);
	zend_string *property_keyFile_name = zend_string_init("keyFile", sizeof("keyFile") - 1, true);
	zend_declare_typed_property(class_entry, property_keyFile_name, &property_keyFile_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_keyFile_name, true);

	zval property_caFile_default_value;
	ZVAL_UNDEF(&property_caFile_default_value);
	zend_string *property_caFile_name = zend_string_init("caFile", sizeof("caFile") - 1, true);
	zend_declare_typed_property(class_entry, property_caFile_name, &property_caFile_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_caFile_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_NodeAddress(zend_class_entry *class_entry_Stringable)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay", "NodeAddress", class_RatchetRelay_NodeAddress_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif
	zend_class_implements(class_entry, 1, class_entry_Stringable);

	zval property_host_default_value;
	ZVAL_UNDEF(&property_host_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_HOST), &property_host_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_port_default_value;
	ZVAL_UNDEF(&property_port_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_PORT), &property_port_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_ServerLimits(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay", "ServerLimits", class_RatchetRelay_ServerLimits_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_maxFrameBytes_default_value;
	ZVAL_UNDEF(&property_maxFrameBytes_default_value);
	zend_string *property_maxFrameBytes_name = zend_string_init("maxFrameBytes", sizeof("maxFrameBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxFrameBytes_name, &property_maxFrameBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxFrameBytes_name, true);

	zval property_transactionMaxBytes_default_value;
	ZVAL_UNDEF(&property_transactionMaxBytes_default_value);
	zend_string *property_transactionMaxBytes_name = zend_string_init("transactionMaxBytes", sizeof("transactionMaxBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_transactionMaxBytes_name, &property_transactionMaxBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_transactionMaxBytes_name, true);

	zval property_transactionMaxMessages_default_value;
	ZVAL_UNDEF(&property_transactionMaxMessages_default_value);
	zend_string *property_transactionMaxMessages_name = zend_string_init("transactionMaxMessages", sizeof("transactionMaxMessages") - 1, true);
	zend_declare_typed_property(class_entry, property_transactionMaxMessages_name, &property_transactionMaxMessages_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_transactionMaxMessages_name, true);

	zval property_transactionTimeoutMs_default_value;
	ZVAL_UNDEF(&property_transactionTimeoutMs_default_value);
	zend_string *property_transactionTimeoutMs_name = zend_string_init("transactionTimeoutMs", sizeof("transactionTimeoutMs") - 1, true);
	zend_declare_typed_property(class_entry, property_transactionTimeoutMs_name, &property_transactionTimeoutMs_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_transactionTimeoutMs_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_Message(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "Message", class_RatchetRelay_Messaging_Message_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_id_default_value;
	ZVAL_UNDEF(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, true);
	zend_string *property_id_class_RatchetRelay_Messaging_MessageId = zend_string_init("RatchetRelay\\Messaging\\MessageId", sizeof("RatchetRelay\\Messaging\\MessageId")-1, 1);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_id_class_RatchetRelay_Messaging_MessageId, 0, 0));
	zend_string_release_ex(property_id_name, true);

	zval property_value_default_value;
	ZVAL_UNDEF(&property_value_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_VALUE), &property_value_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_MessageId(zend_class_entry *class_entry_Stringable)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "MessageId", class_RatchetRelay_Messaging_MessageId_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_Stringable);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_PublishResult(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Messaging\\PublishResult", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Published", NULL);

	zend_enum_add_case_cstr(class_entry, "Duplicate", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AdminInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "AdminInterface", class_RatchetRelay_Admin_AdminInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_Admin(zend_class_entry *class_entry_RatchetRelay_Admin_AdminInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "Admin", class_RatchetRelay_Admin_Admin_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Admin_AdminInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_TopicsInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "TopicsInterface", class_RatchetRelay_Admin_TopicsInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_Topics(zend_class_entry *class_entry_RatchetRelay_Admin_TopicsInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "Topics", class_RatchetRelay_Admin_Topics_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Admin_TopicsInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_TopicOptions(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "TopicOptions", class_RatchetRelay_Admin_TopicOptions_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_partitions_default_value;
	ZVAL_UNDEF(&property_partitions_default_value);
	zend_string *property_partitions_name = zend_string_init("partitions", sizeof("partitions") - 1, true);
	zend_declare_typed_property(class_entry, property_partitions_name, &property_partitions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_partitions_name, true);

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_segmentBytes_default_value;
	ZVAL_UNDEF(&property_segmentBytes_default_value);
	zend_string *property_segmentBytes_name = zend_string_init("segmentBytes", sizeof("segmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_segmentBytes_name, &property_segmentBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_segmentBytes_name, true);

	zval property_retention_default_value;
	ZVAL_UNDEF(&property_retention_default_value);
	zend_string *property_retention_name = zend_string_init("retention", sizeof("retention") - 1, true);
	zend_string *property_retention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_retention_name, &property_retention_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_retention_class_RatchetRelay_Admin_Retention, 0, MAY_BE_NULL));
	zend_string_release_ex(property_retention_name, true);

	zval property_encryption_default_value;
	ZVAL_UNDEF(&property_encryption_default_value);
	zend_string *property_encryption_name = zend_string_init("encryption", sizeof("encryption") - 1, true);
	zend_string *property_encryption_class_RatchetRelay_Admin_Encryption = zend_string_init("RatchetRelay\\Admin\\Encryption", sizeof("RatchetRelay\\Admin\\Encryption")-1, 1);
	zend_declare_typed_property(class_entry, property_encryption_name, &property_encryption_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_encryption_class_RatchetRelay_Admin_Encryption, 0, 0));
	zend_string_release_ex(property_encryption_name, true);

	zval property_group_default_value;
	ZVAL_UNDEF(&property_group_default_value);
	zend_string *property_group_name = zend_string_init("group", sizeof("group") - 1, true);
	zend_declare_typed_property(class_entry, property_group_name, &property_group_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_group_name, true);

	zval property_createGroup_default_value;
	ZVAL_UNDEF(&property_createGroup_default_value);
	zend_string *property_createGroup_name = zend_string_init("createGroup", sizeof("createGroup") - 1, true);
	zend_declare_typed_property(class_entry, property_createGroup_name, &property_createGroup_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_createGroup_name, true);

	zval property_extensions_default_value;
	ZVAL_UNDEF(&property_extensions_default_value);
	zend_string *property_extensions_name = zend_string_init("extensions", sizeof("extensions") - 1, true);
	zend_declare_typed_property(class_entry, property_extensions_name, &property_extensions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_extensions_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_Encryption(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Admin\\Encryption", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "ServerDefault", NULL);

	zend_enum_add_case_cstr(class_entry, "On", NULL);

	zend_enum_add_case_cstr(class_entry, "Off", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_Retention(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "Retention", class_RatchetRelay_Admin_Retention_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_milliseconds_default_value;
	ZVAL_UNDEF(&property_milliseconds_default_value);
	zend_string *property_milliseconds_name = zend_string_init("milliseconds", sizeof("milliseconds") - 1, true);
	zend_declare_typed_property(class_entry, property_milliseconds_name, &property_milliseconds_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_milliseconds_name, true);

	zval property_forever_default_value;
	ZVAL_UNDEF(&property_forever_default_value);
	zend_string *property_forever_name = zend_string_init("forever", sizeof("forever") - 1, true);
	zend_declare_typed_property(class_entry, property_forever_name, &property_forever_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_forever_name, true);

	zval property_serverDefault_default_value;
	ZVAL_UNDEF(&property_serverDefault_default_value);
	zend_string *property_serverDefault_name = zend_string_init("serverDefault", sizeof("serverDefault") - 1, true);
	zend_declare_typed_property(class_entry, property_serverDefault_name, &property_serverDefault_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_serverDefault_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_TopicInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "TopicInfo", class_RatchetRelay_Admin_TopicInfo_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_name_default_value;
	ZVAL_UNDEF(&property_name_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_id_default_value;
	ZVAL_UNDEF(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, true);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_id_name, true);

	zval property_group_default_value;
	ZVAL_UNDEF(&property_group_default_value);
	zend_string *property_group_name = zend_string_init("group", sizeof("group") - 1, true);
	zend_declare_typed_property(class_entry, property_group_name, &property_group_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_group_name, true);

	zval property_partitions_default_value;
	ZVAL_UNDEF(&property_partitions_default_value);
	zend_string *property_partitions_name = zend_string_init("partitions", sizeof("partitions") - 1, true);
	zend_declare_typed_property(class_entry, property_partitions_name, &property_partitions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_partitions_name, true);

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_segmentBytes_default_value;
	ZVAL_UNDEF(&property_segmentBytes_default_value);
	zend_string *property_segmentBytes_name = zend_string_init("segmentBytes", sizeof("segmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_segmentBytes_name, &property_segmentBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_segmentBytes_name, true);

	zval property_retention_default_value;
	ZVAL_UNDEF(&property_retention_default_value);
	zend_string *property_retention_name = zend_string_init("retention", sizeof("retention") - 1, true);
	zend_string *property_retention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_retention_name, &property_retention_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_retention_class_RatchetRelay_Admin_Retention, 0, 0));
	zend_string_release_ex(property_retention_name, true);

	zval property_messageCount_default_value;
	ZVAL_UNDEF(&property_messageCount_default_value);
	zend_string *property_messageCount_name = zend_string_init("messageCount", sizeof("messageCount") - 1, true);
	zend_declare_typed_property(class_entry, property_messageCount_name, &property_messageCount_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_messageCount_name, true);

	zval property_encrypted_default_value;
	ZVAL_UNDEF(&property_encrypted_default_value);
	zend_string *property_encrypted_name = zend_string_init("encrypted", sizeof("encrypted") - 1, true);
	zend_declare_typed_property(class_entry, property_encrypted_name, &property_encrypted_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_encrypted_name, true);

	zval property_settingsVersion_default_value;
	ZVAL_UNDEF(&property_settingsVersion_default_value);
	zend_string *property_settingsVersion_name = zend_string_init("settingsVersion", sizeof("settingsVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_settingsVersion_name, &property_settingsVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_settingsVersion_name, true);

	zval property_extensionVersion_default_value;
	ZVAL_UNDEF(&property_extensionVersion_default_value);
	zend_string *property_extensionVersion_name = zend_string_init("extensionVersion", sizeof("extensionVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_extensionVersion_name, &property_extensionVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_extensionVersion_name, true);

	zval property_extensions_default_value;
	ZVAL_UNDEF(&property_extensions_default_value);
	zend_string *property_extensions_name = zend_string_init("extensions", sizeof("extensions") - 1, true);
	zend_declare_typed_property(class_entry, property_extensions_name, &property_extensions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_extensions_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_TopicChange(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "TopicChange", class_RatchetRelay_Admin_TopicChange_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topic_default_value;
	ZVAL_UNDEF(&property_topic_default_value);
	zend_string *property_topic_name = zend_string_init("topic", sizeof("topic") - 1, true);
	zend_declare_typed_property(class_entry, property_topic_name, &property_topic_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topic_name, true);

	zval property_expectedVersion_default_value;
	ZVAL_UNDEF(&property_expectedVersion_default_value);
	zend_string *property_expectedVersion_name = zend_string_init("expectedVersion", sizeof("expectedVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_expectedVersion_name, &property_expectedVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_expectedVersion_name, true);

	zval property_retention_default_value;
	ZVAL_UNDEF(&property_retention_default_value);
	zend_string *property_retention_name = zend_string_init("retention", sizeof("retention") - 1, true);
	zend_string *property_retention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_retention_name, &property_retention_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_retention_class_RatchetRelay_Admin_Retention, 0, MAY_BE_NULL));
	zend_string_release_ex(property_retention_name, true);

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_segmentBytes_default_value;
	ZVAL_UNDEF(&property_segmentBytes_default_value);
	zend_string *property_segmentBytes_name = zend_string_init("segmentBytes", sizeof("segmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_segmentBytes_name, &property_segmentBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_segmentBytes_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_ExtensionChange(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "ExtensionChange", class_RatchetRelay_Admin_ExtensionChange_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topic_default_value;
	ZVAL_UNDEF(&property_topic_default_value);
	zend_string *property_topic_name = zend_string_init("topic", sizeof("topic") - 1, true);
	zend_declare_typed_property(class_entry, property_topic_name, &property_topic_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topic_name, true);

	zval property_expectedVersion_default_value;
	ZVAL_UNDEF(&property_expectedVersion_default_value);
	zend_string *property_expectedVersion_name = zend_string_init("expectedVersion", sizeof("expectedVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_expectedVersion_name, &property_expectedVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_expectedVersion_name, true);

	zval property_enable_default_value;
	ZVAL_UNDEF(&property_enable_default_value);
	zend_string *property_enable_name = zend_string_init("enable", sizeof("enable") - 1, true);
	zend_declare_typed_property(class_entry, property_enable_name, &property_enable_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_enable_name, true);

	zval property_disable_default_value;
	ZVAL_UNDEF(&property_disable_default_value);
	zend_string *property_disable_name = zend_string_init("disable", sizeof("disable") - 1, true);
	zend_declare_typed_property(class_entry, property_disable_name, &property_disable_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_disable_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_TopicSetting(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Admin\\TopicSetting", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Retention", NULL);

	zend_enum_add_case_cstr(class_entry, "MaxMessageBytes", NULL);

	zend_enum_add_case_cstr(class_entry, "SegmentBytes", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AlterImpact(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "AlterImpact", class_RatchetRelay_Admin_AlterImpact_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	zval property_settingsVersion_default_value;
	ZVAL_UNDEF(&property_settingsVersion_default_value);
	zend_string *property_settingsVersion_name = zend_string_init("settingsVersion", sizeof("settingsVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_settingsVersion_name, &property_settingsVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_settingsVersion_name, true);

	zval property_changed_default_value;
	ZVAL_UNDEF(&property_changed_default_value);
	zend_string *property_changed_name = zend_string_init("changed", sizeof("changed") - 1, true);
	zend_declare_typed_property(class_entry, property_changed_name, &property_changed_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_changed_name, true);

	zval property_reductions_default_value;
	ZVAL_UNDEF(&property_reductions_default_value);
	zend_string *property_reductions_name = zend_string_init("reductions", sizeof("reductions") - 1, true);
	zend_declare_typed_property(class_entry, property_reductions_name, &property_reductions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_reductions_name, true);

	zval property_oldRetention_default_value;
	ZVAL_UNDEF(&property_oldRetention_default_value);
	zend_string *property_oldRetention_name = zend_string_init("oldRetention", sizeof("oldRetention") - 1, true);
	zend_string *property_oldRetention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_oldRetention_name, &property_oldRetention_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_oldRetention_class_RatchetRelay_Admin_Retention, 0, 0));
	zend_string_release_ex(property_oldRetention_name, true);

	zval property_newRetention_default_value;
	ZVAL_UNDEF(&property_newRetention_default_value);
	zend_string *property_newRetention_name = zend_string_init("newRetention", sizeof("newRetention") - 1, true);
	zend_string *property_newRetention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_newRetention_name, &property_newRetention_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_newRetention_class_RatchetRelay_Admin_Retention, 0, 0));
	zend_string_release_ex(property_newRetention_name, true);

	zval property_oldMaxMessageBytes_default_value;
	ZVAL_UNDEF(&property_oldMaxMessageBytes_default_value);
	zend_string *property_oldMaxMessageBytes_name = zend_string_init("oldMaxMessageBytes", sizeof("oldMaxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_oldMaxMessageBytes_name, &property_oldMaxMessageBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldMaxMessageBytes_name, true);

	zval property_newMaxMessageBytes_default_value;
	ZVAL_UNDEF(&property_newMaxMessageBytes_default_value);
	zend_string *property_newMaxMessageBytes_name = zend_string_init("newMaxMessageBytes", sizeof("newMaxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_newMaxMessageBytes_name, &property_newMaxMessageBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_newMaxMessageBytes_name, true);

	zval property_oldSegmentBytes_default_value;
	ZVAL_UNDEF(&property_oldSegmentBytes_default_value);
	zend_string *property_oldSegmentBytes_name = zend_string_init("oldSegmentBytes", sizeof("oldSegmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_oldSegmentBytes_name, &property_oldSegmentBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldSegmentBytes_name, true);

	zval property_newSegmentBytes_default_value;
	ZVAL_UNDEF(&property_newSegmentBytes_default_value);
	zend_string *property_newSegmentBytes_name = zend_string_init("newSegmentBytes", sizeof("newSegmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_newSegmentBytes_name, &property_newSegmentBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_newSegmentBytes_name, true);

	zval property_removedFiles_default_value;
	ZVAL_UNDEF(&property_removedFiles_default_value);
	zend_string *property_removedFiles_name = zend_string_init("removedFiles", sizeof("removedFiles") - 1, true);
	zend_declare_typed_property(class_entry, property_removedFiles_name, &property_removedFiles_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removedFiles_name, true);

	zval property_removedBytes_default_value;
	ZVAL_UNDEF(&property_removedBytes_default_value);
	zend_string *property_removedBytes_name = zend_string_init("removedBytes", sizeof("removedBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_removedBytes_name, &property_removedBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removedBytes_name, true);

	zval property_removedMessages_default_value;
	ZVAL_UNDEF(&property_removedMessages_default_value);
	zend_string *property_removedMessages_name = zend_string_init("removedMessages", sizeof("removedMessages") - 1, true);
	zend_declare_typed_property(class_entry, property_removedMessages_name, &property_removedMessages_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removedMessages_name, true);

	zval property_measured_default_value;
	ZVAL_UNDEF(&property_measured_default_value);
	zend_string *property_measured_name = zend_string_init("measured", sizeof("measured") - 1, true);
	zend_declare_typed_property(class_entry, property_measured_name, &property_measured_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_measured_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_DropImpact(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "DropImpact", class_RatchetRelay_Admin_DropImpact_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	zval property_partitions_default_value;
	ZVAL_UNDEF(&property_partitions_default_value);
	zend_string *property_partitions_name = zend_string_init("partitions", sizeof("partitions") - 1, true);
	zend_declare_typed_property(class_entry, property_partitions_name, &property_partitions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_partitions_name, true);

	zval property_messageCount_default_value;
	ZVAL_UNDEF(&property_messageCount_default_value);
	zend_string *property_messageCount_name = zend_string_init("messageCount", sizeof("messageCount") - 1, true);
	zend_declare_typed_property(class_entry, property_messageCount_name, &property_messageCount_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_messageCount_name, true);

	zval property_bytes_default_value;
	ZVAL_UNDEF(&property_bytes_default_value);
	zend_string *property_bytes_name = zend_string_init("bytes", sizeof("bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_bytes_name, &property_bytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_bytes_name, true);

	zval property_aclRules_default_value;
	ZVAL_UNDEF(&property_aclRules_default_value);
	zend_string *property_aclRules_name = zend_string_init("aclRules", sizeof("aclRules") - 1, true);
	zend_declare_typed_property(class_entry, property_aclRules_name, &property_aclRules_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_aclRules_name, true);

	zval property_activeConsumers_default_value;
	ZVAL_UNDEF(&property_activeConsumers_default_value);
	zend_string *property_activeConsumers_name = zend_string_init("activeConsumers", sizeof("activeConsumers") - 1, true);
	zend_declare_typed_property(class_entry, property_activeConsumers_name, &property_activeConsumers_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_activeConsumers_name, true);

	zval property_cursors_default_value;
	ZVAL_UNDEF(&property_cursors_default_value);
	zend_string *property_cursors_name = zend_string_init("cursors", sizeof("cursors") - 1, true);
	zend_declare_typed_property(class_entry, property_cursors_name, &property_cursors_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_cursors_name, true);

	zval property_stagedTransactions_default_value;
	ZVAL_UNDEF(&property_stagedTransactions_default_value);
	zend_string *property_stagedTransactions_name = zend_string_init("stagedTransactions", sizeof("stagedTransactions") - 1, true);
	zend_declare_typed_property(class_entry, property_stagedTransactions_name, &property_stagedTransactions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_stagedTransactions_name, true);

	zval property_preparedTransactions_default_value;
	ZVAL_UNDEF(&property_preparedTransactions_default_value);
	zend_string *property_preparedTransactions_name = zend_string_init("preparedTransactions", sizeof("preparedTransactions") - 1, true);
	zend_declare_typed_property(class_entry, property_preparedTransactions_name, &property_preparedTransactions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_preparedTransactions_name, true);

	zval property_droppedGroup_default_value;
	ZVAL_UNDEF(&property_droppedGroup_default_value);
	zend_string *property_droppedGroup_name = zend_string_init("droppedGroup", sizeof("droppedGroup") - 1, true);
	zend_declare_typed_property(class_entry, property_droppedGroup_name, &property_droppedGroup_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_droppedGroup_name, true);

	zval property_droppedGroupBytes_default_value;
	ZVAL_UNDEF(&property_droppedGroupBytes_default_value);
	zend_string *property_droppedGroupBytes_name = zend_string_init("droppedGroupBytes", sizeof("droppedGroupBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_droppedGroupBytes_name, &property_droppedGroupBytes_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_droppedGroupBytes_name, true);

	zval property_measured_default_value;
	ZVAL_UNDEF(&property_measured_default_value);
	zend_string *property_measured_name = zend_string_init("measured", sizeof("measured") - 1, true);
	zend_declare_typed_property(class_entry, property_measured_name, &property_measured_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_measured_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_ExtensionImpact(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "ExtensionImpact", class_RatchetRelay_Admin_ExtensionImpact_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	zval property_extensionVersion_default_value;
	ZVAL_UNDEF(&property_extensionVersion_default_value);
	zend_string *property_extensionVersion_name = zend_string_init("extensionVersion", sizeof("extensionVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_extensionVersion_name, &property_extensionVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_extensionVersion_name, true);

	zval property_added_default_value;
	ZVAL_UNDEF(&property_added_default_value);
	zend_string *property_added_name = zend_string_init("added", sizeof("added") - 1, true);
	zend_declare_typed_property(class_entry, property_added_name, &property_added_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_added_name, true);

	zval property_removed_default_value;
	ZVAL_UNDEF(&property_removed_default_value);
	zend_string *property_removed_name = zend_string_init("removed", sizeof("removed") - 1, true);
	zend_declare_typed_property(class_entry, property_removed_name, &property_removed_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removed_name, true);

	zval property_enabledCount_default_value;
	ZVAL_UNDEF(&property_enabledCount_default_value);
	zend_string *property_enabledCount_name = zend_string_init("enabledCount", sizeof("enabledCount") - 1, true);
	zend_declare_typed_property(class_entry, property_enabledCount_name, &property_enabledCount_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_enabledCount_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_SampledMessage(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "SampledMessage", class_RatchetRelay_Admin_SampledMessage_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_sequence_default_value;
	ZVAL_UNDEF(&property_sequence_default_value);
	zend_string *property_sequence_name = zend_string_init("sequence", sizeof("sequence") - 1, true);
	zend_declare_typed_property(class_entry, property_sequence_name, &property_sequence_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_sequence_name, true);

	zval property_commitTime_default_value;
	ZVAL_UNDEF(&property_commitTime_default_value);
	zend_string *property_commitTime_name = zend_string_init("commitTime", sizeof("commitTime") - 1, true);
	zend_string *property_commitTime_class_DateTimeImmutable = zend_string_init("DateTimeImmutable", sizeof("DateTimeImmutable")-1, 1);
	zend_declare_typed_property(class_entry, property_commitTime_name, &property_commitTime_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_commitTime_class_DateTimeImmutable, 0, 0));
	zend_string_release_ex(property_commitTime_name, true);

	zval property_messageId_default_value;
	ZVAL_UNDEF(&property_messageId_default_value);
	zend_string *property_messageId_name = zend_string_init("messageId", sizeof("messageId") - 1, true);
	zend_string *property_messageId_class_RatchetRelay_Messaging_MessageId = zend_string_init("RatchetRelay\\Messaging\\MessageId", sizeof("RatchetRelay\\Messaging\\MessageId")-1, 1);
	zend_declare_typed_property(class_entry, property_messageId_name, &property_messageId_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_messageId_class_RatchetRelay_Messaging_MessageId, 0, 0));
	zend_string_release_ex(property_messageId_name, true);

	zval property_value_default_value;
	ZVAL_UNDEF(&property_value_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_VALUE), &property_value_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));

	zval property_valueSize_default_value;
	ZVAL_UNDEF(&property_valueSize_default_value);
	zend_string *property_valueSize_name = zend_string_init("valueSize", sizeof("valueSize") - 1, true);
	zend_declare_typed_property(class_entry, property_valueSize_name, &property_valueSize_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_valueSize_name, true);

	zval property_schemaVersion_default_value;
	ZVAL_UNDEF(&property_schemaVersion_default_value);
	zend_string *property_schemaVersion_name = zend_string_init("schemaVersion", sizeof("schemaVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_schemaVersion_name, &property_schemaVersion_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_schemaVersion_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AclsInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "AclsInterface", class_RatchetRelay_Admin_AclsInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_Acls(zend_class_entry *class_entry_RatchetRelay_Admin_AclsInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "Acls", class_RatchetRelay_Admin_Acls_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Admin_AclsInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AclTable(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "AclTable", class_RatchetRelay_Admin_AclTable_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_version_default_value;
	ZVAL_UNDEF(&property_version_default_value);
	zend_string *property_version_name = zend_string_init("version", sizeof("version") - 1, true);
	zend_declare_typed_property(class_entry, property_version_name, &property_version_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_version_name, true);

	zval property_rules_default_value;
	ZVAL_UNDEF(&property_rules_default_value);
	zend_string *property_rules_name = zend_string_init("rules", sizeof("rules") - 1, true);
	zend_declare_typed_property(class_entry, property_rules_name, &property_rules_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_rules_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AclRule(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "AclRule", class_RatchetRelay_Admin_AclRule_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_principalPattern_default_value;
	ZVAL_UNDEF(&property_principalPattern_default_value);
	zend_string *property_principalPattern_name = zend_string_init("principalPattern", sizeof("principalPattern") - 1, true);
	zend_declare_typed_property(class_entry, property_principalPattern_name, &property_principalPattern_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_principalPattern_name, true);

	zval property_topicPattern_default_value;
	ZVAL_UNDEF(&property_topicPattern_default_value);
	zend_string *property_topicPattern_name = zend_string_init("topicPattern", sizeof("topicPattern") - 1, true);
	zend_declare_typed_property(class_entry, property_topicPattern_name, &property_topicPattern_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topicPattern_name, true);

	zval property_actions_default_value;
	ZVAL_UNDEF(&property_actions_default_value);
	zend_string *property_actions_name = zend_string_init("actions", sizeof("actions") - 1, true);
	zend_declare_typed_property(class_entry, property_actions_name, &property_actions_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_actions_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AclAction(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Admin\\AclAction", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Publish", NULL);

	zend_enum_add_case_cstr(class_entry, "Consume", NULL);

	zend_enum_add_case_cstr(class_entry, "Admin", NULL);

	zend_enum_add_case_cstr(class_entry, "Monitor", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_AclChange(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "AclChange", class_RatchetRelay_Admin_AclChange_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_expectedVersion_default_value;
	ZVAL_UNDEF(&property_expectedVersion_default_value);
	zend_string *property_expectedVersion_name = zend_string_init("expectedVersion", sizeof("expectedVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_expectedVersion_name, &property_expectedVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_expectedVersion_name, true);

	zval property_rows_default_value;
	ZVAL_EMPTY_ARRAY(&property_rows_default_value);
	zend_string *property_rows_name = zend_string_init("rows", sizeof("rows") - 1, true);
	zend_declare_typed_property(class_entry, property_rows_name, &property_rows_default_value, ZEND_ACC_PRIVATE, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_rows_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_ExtensionsInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "ExtensionsInterface", class_RatchetRelay_Admin_ExtensionsInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_Extensions(zend_class_entry *class_entry_RatchetRelay_Admin_ExtensionsInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "Extensions", class_RatchetRelay_Admin_Extensions_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Admin_ExtensionsInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_ExtensionReply(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "ExtensionReply", class_RatchetRelay_Admin_ExtensionReply_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_code_default_value;
	ZVAL_UNDEF(&property_code_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_CODE), &property_code_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));

	zval property_text_default_value;
	ZVAL_UNDEF(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, true);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_text_name, true);

	zval property_body_default_value;
	ZVAL_UNDEF(&property_body_default_value);
	zend_string *property_body_name = zend_string_init("body", sizeof("body") - 1, true);
	zend_declare_typed_property(class_entry, property_body_name, &property_body_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_body_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_RatchetException(zend_class_entry *class_entry_RuntimeException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "RatchetException", class_RatchetRelay_Exception_RatchetException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RuntimeException, ZEND_ACC_ABSTRACT);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RuntimeException);
	class_entry->ce_flags |= ZEND_ACC_ABSTRACT;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_ConnectionException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "ConnectionException", class_RatchetRelay_Exception_ConnectionException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_TlsException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "TlsException", class_RatchetRelay_Exception_TlsException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_ServerException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "ServerException", class_RatchetRelay_Exception_ServerException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_errorCode_default_value;
	ZVAL_UNDEF(&property_errorCode_default_value);
	zend_string *property_errorCode_name = zend_string_init("errorCode", sizeof("errorCode") - 1, true);
	zend_string *property_errorCode_class_RatchetRelay_Exception_ErrorCode = zend_string_init("RatchetRelay\\Exception\\ErrorCode", sizeof("RatchetRelay\\Exception\\ErrorCode")-1, 1);
	zend_declare_typed_property(class_entry, property_errorCode_name, &property_errorCode_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_errorCode_class_RatchetRelay_Exception_ErrorCode, 0, 0));
	zend_string_release_ex(property_errorCode_name, true);

	zval property_rawCode_default_value;
	ZVAL_UNDEF(&property_rawCode_default_value);
	zend_string *property_rawCode_name = zend_string_init("rawCode", sizeof("rawCode") - 1, true);
	zend_declare_typed_property(class_entry, property_rawCode_name, &property_rawCode_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_rawCode_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_RejectedException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "RejectedException", class_RatchetRelay_Exception_RejectedException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_extension_default_value;
	ZVAL_UNDEF(&property_extension_default_value);
	zend_string *property_extension_name = zend_string_init("extension", sizeof("extension") - 1, true);
	zend_declare_typed_property(class_entry, property_extension_name, &property_extension_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_extension_name, true);

	zval property_extensionCode_default_value;
	ZVAL_UNDEF(&property_extensionCode_default_value);
	zend_string *property_extensionCode_name = zend_string_init("extensionCode", sizeof("extensionCode") - 1, true);
	zend_declare_typed_property(class_entry, property_extensionCode_name, &property_extensionCode_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_extensionCode_name, true);

	zval property_text_default_value;
	ZVAL_UNDEF(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, true);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_text_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_StaleVersionException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "StaleVersionException", class_RatchetRelay_Exception_StaleVersionException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_CreatedButNotReadException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "CreatedButNotReadException", class_RatchetRelay_Exception_CreatedButNotReadException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_topicName_default_value;
	ZVAL_UNDEF(&property_topicName_default_value);
	zend_string *property_topicName_name = zend_string_init("topicName", sizeof("topicName") - 1, true);
	zend_declare_typed_property(class_entry, property_topicName_name, &property_topicName_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topicName_name, true);

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PUBLIC|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_ErrorCode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Exception\\ErrorCode", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Unknown", NULL);

	zend_enum_add_case_cstr(class_entry, "BadRequest", NULL);

	zend_enum_add_case_cstr(class_entry, "Denied", NULL);

	zend_enum_add_case_cstr(class_entry, "TopicExists", NULL);

	zend_enum_add_case_cstr(class_entry, "NoLeader", NULL);

	zend_enum_add_case_cstr(class_entry, "TooManyConnections", NULL);

	zend_enum_add_case_cstr(class_entry, "Busy", NULL);

	zend_enum_add_case_cstr(class_entry, "Internal", NULL);

	zend_enum_add_case_cstr(class_entry, "AclVersion", NULL);

	zend_enum_add_case_cstr(class_entry, "NotFound", NULL);

	zend_enum_add_case_cstr(class_entry, "Limit", NULL);

	zend_enum_add_case_cstr(class_entry, "UnknownTopic", NULL);

	zend_enum_add_case_cstr(class_entry, "MessageTooLarge", NULL);

	zend_enum_add_case_cstr(class_entry, "TxnTooLarge", NULL);

	zend_enum_add_case_cstr(class_entry, "TxnAborted", NULL);

	zend_enum_add_case_cstr(class_entry, "TxnUnknown", NULL);

	zend_enum_add_case_cstr(class_entry, "TxnCommitted", NULL);

	zend_enum_add_case_cstr(class_entry, "UnknownSubscription", NULL);

	zend_enum_add_case_cstr(class_entry, "CursorBehindRetention", NULL);

	zend_enum_add_case_cstr(class_entry, "TopicDeleted", NULL);

	zend_enum_add_case_cstr(class_entry, "TopicVersion", NULL);

	zend_enum_add_case_cstr(class_entry, "ConfirmRequired", NULL);

	zend_enum_add_case_cstr(class_entry, "Conflict", NULL);

	zend_enum_add_case_cstr(class_entry, "ExtMissing", NULL);

	zend_enum_add_case_cstr(class_entry, "ExtUnknownOp", NULL);

	zend_enum_add_case_cstr(class_entry, "ExtFailed", NULL);

	zend_enum_add_case_cstr(class_entry, "NotAccepting", NULL);

	zend_enum_add_case_cstr(class_entry, "MemberExists", NULL);

	zend_enum_add_case_cstr(class_entry, "NotMember", NULL);

	zend_enum_add_case_cstr(class_entry, "NotCaughtUp", NULL);

	zend_enum_add_case_cstr(class_entry, "MemberIsLeader", NULL);

	zend_enum_add_case_cstr(class_entry, "MemberIdConflict", NULL);

	zend_enum_add_case_cstr(class_entry, "Forming", NULL);

	zend_enum_add_case_cstr(class_entry, "NotForming", NULL);

	zend_enum_add_case_cstr(class_entry, "SelfNotInList", NULL);

	zend_enum_add_case_cstr(class_entry, "FoundMismatch", NULL);

	zend_enum_add_case_cstr(class_entry, "MinVotersFloor", NULL);

	zend_enum_add_case_cstr(class_entry, "MinVotersAbove", NULL);

	zend_enum_add_case_cstr(class_entry, "TxnGroups", NULL);

	zend_enum_add_case_cstr(class_entry, "GroupExists", NULL);

	zend_enum_add_case_cstr(class_entry, "NotVoter", NULL);

	zend_enum_add_case_cstr(class_entry, "NoCandidate", NULL);

	zend_enum_add_case_cstr(class_entry, "Founded", NULL);

	return class_entry;
}
