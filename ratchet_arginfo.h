/* This is a generated file, edit ratchet.stub.php instead.
 * Stub hash: b6964cf88a442ee894aeb886d2790a8034916014 */

#include "zend_enum.h"

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_send, 0, 2, RatchetRelay\\Messaging\\PublishResult, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, message, RatchetRelay\\Messaging\\OutgoingMessage, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_subscribe, 0, 2, RatchetRelay\\Messaging\\Subscription, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, options, RatchetRelay\\Messaging\\SubscribeOptions, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_serverLimits, 0, 0, RatchetRelay\\ServerLimits, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_admin, 0, 0, RatchetRelay\\Admin\\AdminInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_ClientInterface_cluster, 0, 0, RatchetRelay\\Cluster\\ClusterInterface, 0)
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

#define arginfo_class_RatchetRelay_Client_subscribe arginfo_class_RatchetRelay_ClientInterface_subscribe

#define arginfo_class_RatchetRelay_Client_serverLimits arginfo_class_RatchetRelay_ClientInterface_serverLimits

#define arginfo_class_RatchetRelay_Client_admin arginfo_class_RatchetRelay_ClientInterface_admin

#define arginfo_class_RatchetRelay_Client_cluster arginfo_class_RatchetRelay_ClientInterface_cluster

#define arginfo_class_RatchetRelay_Client_close arginfo_class_RatchetRelay_ClientInterface_close

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_TlsConfig___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, certFile, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, keyFile, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, caFile, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_TlsConfig_certFile, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_TlsConfig_keyFile arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_TlsConfig_caFile arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_NodeAddress___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, host, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, port, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_NodeAddress_parse, 0, 1, RatchetRelay\\\116odeAddress, 0)
	ZEND_ARG_TYPE_INFO(0, hostPort, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_NodeAddress___toString arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_NodeAddress_host arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_NodeAddress_port, 0, 0, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_ServerLimits___construct, 0, 0, 5)
	ZEND_ARG_TYPE_INFO(0, maxMessageBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, maxFrameBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, transactionMaxBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, transactionMaxMessages, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, transactionTimeoutMs, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxInFlight, IS_LONG, 0, "1")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_ServerLimits_maxMessageBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_ServerLimits_maxFrameBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_ServerLimits_transactionMaxBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_ServerLimits_transactionMaxMessages arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_ServerLimits_transactionTimeoutMs arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_ServerLimits_maxInFlight arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Messaging_OutgoingMessage___construct, 0, 0, 2)
	ZEND_ARG_OBJ_INFO(0, id, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, headers, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_OutgoingMessage_id, 0, 0, RatchetRelay\\Messaging\\MessageId, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_OutgoingMessage_value arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_OutgoingMessage_header, 0, 1, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_MessageId_random arginfo_class_RatchetRelay_Messaging_OutgoingMessage_id

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_fromParts, 0, 0, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_VARIADIC_TYPE_INFO(0, parts, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_fromBytes, 0, 1, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_fromUuid, 0, 1, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, uuid, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_MessageId_toBytes arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Messaging_MessageId_toUuid arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_MessageId_equals, 0, 1, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, other, RatchetRelay\\Messaging\\MessageId, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_MessageId___toString arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Messaging_Subscription___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_Subscription_take, 0, 0, RatchetRelay\\Messaging\\Batch, 1)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_Subscription_seek, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, position, RatchetRelay\\Messaging\\SeekPosition, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_Subscription_topic arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Messaging_Subscription_name arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Messaging_Subscription_close arginfo_class_RatchetRelay_ClientInterface_close

#define arginfo_class_RatchetRelay_Messaging_Batch___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Messaging_Batch_messages arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Messaging_Batch_ack arginfo_class_RatchetRelay_ClientInterface_close

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_Batch_ackTo, 0, 1, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, sequence, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_sequence arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_IncomingMessage_commitTime, 0, 0, DateTimeImmutable, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_messageId arginfo_class_RatchetRelay_Messaging_OutgoingMessage_id

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_value arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_schemaVersion arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered, 0, 0, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_headers arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_header arginfo_class_RatchetRelay_Messaging_OutgoingMessage_header

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_isTransactionStart arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Messaging_IncomingMessage_isTransactionEnd arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Messaging_SeekPosition___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_SeekPosition_earliest, 0, 0, RatchetRelay\\Messaging\\SeekPosition, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_SeekPosition_latest arginfo_class_RatchetRelay_Messaging_SeekPosition_earliest

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_SeekPosition_sequence, 0, 1, RatchetRelay\\Messaging\\SeekPosition, 0)
	ZEND_ARG_TYPE_INFO(0, sequence, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_SeekPosition_time, 0, 1, RatchetRelay\\Messaging\\SeekPosition, 0)
	ZEND_ARG_OBJ_INFO(0, time, DateTimeInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Messaging_SubscribeOptions___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, batchMaxMessages, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, batchMaxBytes, IS_LONG, 1, "null")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, start, RatchetRelay\\Messaging\\StartPosition, 0, "RatchetRelay\\Messaging\\StartPosition::Resume")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages, 0, 0, IS_LONG, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxBytes arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Messaging_SubscribeOptions_start, 0, 0, RatchetRelay\\Messaging\\StartPosition, 0)
ZEND_END_ARG_INFO()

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

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_update, 0, 1, RatchetRelay\\Admin\\\125pdateImpact, 0)
	ZEND_ARG_OBJ_INFO(0, change, RatchetRelay\\Admin\\TopicChange, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicsInterface_previewUpdate arginfo_class_RatchetRelay_Admin_TopicsInterface_update

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicsInterface_delete, 0, 1, RatchetRelay\\Admin\\DeleteImpact, 0)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicsInterface_previewDelete arginfo_class_RatchetRelay_Admin_TopicsInterface_delete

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

#define arginfo_class_RatchetRelay_Admin_Topics_update arginfo_class_RatchetRelay_Admin_TopicsInterface_update

#define arginfo_class_RatchetRelay_Admin_Topics_previewUpdate arginfo_class_RatchetRelay_Admin_TopicsInterface_update

#define arginfo_class_RatchetRelay_Admin_Topics_delete arginfo_class_RatchetRelay_Admin_TopicsInterface_delete

#define arginfo_class_RatchetRelay_Admin_Topics_previewDelete arginfo_class_RatchetRelay_Admin_TopicsInterface_delete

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
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, newGroup, _IS_BOOL, 0, "false")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, extensions, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicOptions_partitions arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

#define arginfo_class_RatchetRelay_Admin_TopicOptions_maxMessageBytes arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

#define arginfo_class_RatchetRelay_Admin_TopicOptions_segmentBytes arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicOptions_retention, 0, 0, RatchetRelay\\Admin\\Retention, 1)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicOptions_encryption, 0, 0, RatchetRelay\\Admin\\Encryption, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicOptions_group, 0, 0, IS_STRING, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicOptions_isNewGroup arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Admin_TopicOptions_extensions arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Admin_Retention___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_Retention_ofMillis, 0, 1, RatchetRelay\\Admin\\Retention, 0)
	ZEND_ARG_TYPE_INFO(0, milliseconds, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_Retention_forever, 0, 0, RatchetRelay\\Admin\\Retention, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Retention_serverDefault arginfo_class_RatchetRelay_Admin_Retention_forever

#define arginfo_class_RatchetRelay_Admin_Retention_milliseconds arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

#define arginfo_class_RatchetRelay_Admin_Retention_isForever arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Admin_Retention_isServerDefault arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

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

#define arginfo_class_RatchetRelay_Admin_TopicInfo_name arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_TopicInfo_id arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_group arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_TopicInfo_partitions arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_maxMessageBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_segmentBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_retention arginfo_class_RatchetRelay_Admin_Retention_forever

#define arginfo_class_RatchetRelay_Admin_TopicInfo_messageCount arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_isEncrypted arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Admin_TopicInfo_settingsVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_extensionVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicInfo_extensions arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_TopicChange___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, topic, RatchetRelay\\Admin\\TopicInfo, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, retention, RatchetRelay\\Admin\\Retention, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxMessageBytes, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, segmentBytes, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_TopicChange_topic arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_TopicChange_expectedVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_TopicChange_retention arginfo_class_RatchetRelay_Admin_TopicOptions_retention

#define arginfo_class_RatchetRelay_Admin_TopicChange_maxMessageBytes arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

#define arginfo_class_RatchetRelay_Admin_TopicChange_segmentBytes arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionChange___construct, 0, 0, 1)
	ZEND_ARG_OBJ_INFO(0, topic, RatchetRelay\\Admin\\TopicInfo, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, enable, IS_ARRAY, 0, "[]")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, disable, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_ExtensionChange_topic arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_ExtensionChange_expectedVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_ExtensionChange_enable arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Admin_ExtensionChange_disable arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_UpdateImpact___construct, 0, 0, 14)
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

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_topicId arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_settingsVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_changed arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_reductions arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_oldRetention arginfo_class_RatchetRelay_Admin_Retention_forever

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_newRetention arginfo_class_RatchetRelay_Admin_Retention_forever

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_oldMaxMessageBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_newMaxMessageBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_oldSegmentBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_newSegmentBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_removedFiles arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_removedBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_removedMessages arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_UpdateImpact_isMeasured arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_DeleteImpact___construct, 0, 0, 12)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, partitions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, messageCount, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, aclRules, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, activeConsumers, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, cursors, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, stagedTransactions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, preparedTransactions, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, deletedGroup, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, deletedGroupBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, measured, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_topicId arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_partitions arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_messageCount arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_bytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_aclRules arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_activeConsumers arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_cursors arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_stagedTransactions arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_preparedTransactions arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_deletedGroup arginfo_class_RatchetRelay_Admin_TopicOptions_group

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_deletedGroupBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_DeleteImpact_isMeasured arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionImpact___construct, 0, 0, 5)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, extensionVersion, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, added, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, removed, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, enabledCount, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_ExtensionImpact_topicId arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_ExtensionImpact_extensionVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_ExtensionImpact_added arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_ExtensionImpact_removed arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_ExtensionImpact_enabledCount arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_SampledMessage___construct, 0, 0, 6)
	ZEND_ARG_TYPE_INFO(0, sequence, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, commitTime, DateTimeImmutable, 0)
	ZEND_ARG_OBJ_INFO(0, messageId, RatchetRelay\\Messaging\\MessageId, 0)
	ZEND_ARG_TYPE_INFO(0, value, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, valueSize, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, schemaVersion, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, headers, IS_ARRAY, 0, "[]")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_SampledMessage_sequence arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_SampledMessage_commitTime arginfo_class_RatchetRelay_Messaging_IncomingMessage_commitTime

#define arginfo_class_RatchetRelay_Admin_SampledMessage_messageId arginfo_class_RatchetRelay_Messaging_OutgoingMessage_id

#define arginfo_class_RatchetRelay_Admin_SampledMessage_value arginfo_class_RatchetRelay_Admin_TopicOptions_group

#define arginfo_class_RatchetRelay_Admin_SampledMessage_valueSize arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_SampledMessage_schemaVersion arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_SampledMessage_headers arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Admin_SampledMessage_header arginfo_class_RatchetRelay_Messaging_OutgoingMessage_header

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

#define arginfo_class_RatchetRelay_Admin_AclTable_version arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_AclTable_rules arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_AclRule___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, principalPattern, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topicPattern, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, actions, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_AclRule_principalPattern arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_AclRule_topicPattern arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_AclRule_actions arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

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

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionsInterface_protobuf, 0, 0, RatchetRelay\\Extension\\Protobuf\\ProtobufSchemasInterface, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_Extensions___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Admin_Extensions_call arginfo_class_RatchetRelay_Admin_ExtensionsInterface_call

#define arginfo_class_RatchetRelay_Admin_Extensions_protobuf arginfo_class_RatchetRelay_Admin_ExtensionsInterface_protobuf

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Admin_ExtensionReply___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, code, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, body, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Admin_ExtensionReply_code arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Admin_ExtensionReply_text arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Admin_ExtensionReply_body arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterInterface_nodes, 0, 0, RatchetRelay\\Cluster\\\116odesInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterInterface_groups, 0, 0, RatchetRelay\\Cluster\\DataGroupsInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterInterface_settings, 0, 0, RatchetRelay\\Cluster\\SettingsInterface, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterInterface_health, 0, 0, RatchetRelay\\Cluster\\ClusterHealth, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_Cluster___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Cluster_Cluster_nodes arginfo_class_RatchetRelay_Cluster_ClusterInterface_nodes

#define arginfo_class_RatchetRelay_Cluster_Cluster_groups arginfo_class_RatchetRelay_Cluster_ClusterInterface_groups

#define arginfo_class_RatchetRelay_Cluster_Cluster_settings arginfo_class_RatchetRelay_Cluster_ClusterInterface_settings

#define arginfo_class_RatchetRelay_Cluster_Cluster_health arginfo_class_RatchetRelay_Cluster_ClusterInterface_health

#define arginfo_class_RatchetRelay_Cluster_NodesInterface_list arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodesInterface_health, 0, 0, RatchetRelay\\Cluster\\\116odeHealth, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, node, RatchetRelay\\\116odeAddress, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodesInterface_add, 0, 1, RatchetRelay\\Cluster\\\116odeInfo, 0)
	ZEND_ARG_OBJ_INFO(0, node, RatchetRelay\\\116odeAddress, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, waitFor, RatchetRelay\\Cluster\\WaitFor, 0, "RatchetRelay\\Cluster\\WaitFor::Member")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodesInterface_addReadOnly, 0, 1, RatchetRelay\\Cluster\\\116odeInfo, 0)
	ZEND_ARG_OBJ_INFO(0, node, RatchetRelay\\\116odeAddress, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_NodesInterface_promote arginfo_class_RatchetRelay_Cluster_NodesInterface_addReadOnly

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodesInterface_remove, 0, 1, IS_VOID, 0)
	ZEND_ARG_OBJ_INFO(0, node, RatchetRelay\\\116odeAddress, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_Nodes___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Cluster_Nodes_list arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_Nodes_health arginfo_class_RatchetRelay_Cluster_NodesInterface_health

#define arginfo_class_RatchetRelay_Cluster_Nodes_add arginfo_class_RatchetRelay_Cluster_NodesInterface_add

#define arginfo_class_RatchetRelay_Cluster_Nodes_addReadOnly arginfo_class_RatchetRelay_Cluster_NodesInterface_addReadOnly

#define arginfo_class_RatchetRelay_Cluster_Nodes_promote arginfo_class_RatchetRelay_Cluster_NodesInterface_addReadOnly

#define arginfo_class_RatchetRelay_Cluster_Nodes_remove arginfo_class_RatchetRelay_Cluster_NodesInterface_remove

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodeInfo___construct, 0, 0, 7)
	ZEND_ARG_TYPE_INFO(0, id, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, address, RatchetRelay\\\116odeAddress, 0)
	ZEND_ARG_TYPE_INFO(0, voting, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, readOnly, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, answeringNode, _IS_BOOL, 0)
	ZEND_ARG_OBJ_INFO(0, health, RatchetRelay\\Cluster\\\116odeHealth, 0)
	ZEND_ARG_TYPE_INFO(0, healthReportAgeMs, IS_LONG, 1)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, groupNotOpen, _IS_BOOL, 0, "false")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_NodeInfo_id arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodeInfo_address, 0, 0, RatchetRelay\\\116odeAddress, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_NodeInfo_isVoting arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Cluster_NodeInfo_isReadOnly arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Cluster_NodeInfo_isAnsweringNode arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodeInfo_health, 0, 0, RatchetRelay\\Cluster\\\116odeHealth, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_NodeInfo_healthReportAgeMs arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages

#define arginfo_class_RatchetRelay_Cluster_NodeInfo_isGroupNotOpen arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodeHealth___construct, 0, 0, 3)
	ZEND_ARG_OBJ_INFO(0, state, RatchetRelay\\Cluster\\HealthState, 0)
	ZEND_ARG_TYPE_INFO(0, reasons, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, unknownReasonBits, IS_LONG, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_NodeHealth_state, 0, 0, RatchetRelay\\Cluster\\HealthState, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_NodeHealth_reasons arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_NodeHealth_unknownReasonBits arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterHealth___construct, 0, 0, 2)
	ZEND_ARG_OBJ_INFO(0, worstState, RatchetRelay\\Cluster\\HealthState, 0)
	ZEND_ARG_TYPE_INFO(0, nodes, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_ClusterHealth_worstState arginfo_class_RatchetRelay_Cluster_NodeHealth_state

#define arginfo_class_RatchetRelay_Cluster_ClusterHealth_nodes arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_list arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_transferLeader, 0, 1, RatchetRelay\\Cluster\\\116odeInfo, 0)
	ZEND_ARG_TYPE_INFO(0, group, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, to, RatchetRelay\\\116odeAddress, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_DataGroups___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Cluster_DataGroups_list arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_DataGroups_transferLeader arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_transferLeader

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_DataGroupInfo___construct, 0, 0, 14)
	ZEND_ARG_TYPE_INFO(0, name, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, leader, RatchetRelay\\Cluster\\\116odeInfo, 1)
	ZEND_ARG_TYPE_INFO(0, members, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, voters, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, learners, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, topicCount, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, txlogBytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, zoneFilter, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, tagFilters, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, clusterGroup, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, defaultGroup, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, degraded, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, hostedByAnsweringNode, _IS_BOOL, 0)
	ZEND_ARG_TYPE_INFO(0, leaderTransferRunning, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_name arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_DataGroupInfo_leader, 0, 0, RatchetRelay\\Cluster\\\116odeInfo, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_members arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_voters arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_learners arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_topicCount arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_txlogBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_zoneFilter arginfo_class_RatchetRelay_Admin_TopicOptions_group

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_tagFilters arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isClusterGroup arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isDefaultGroup arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isDegraded arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isHostedByAnsweringNode arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isLeaderTransferRunning arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_SettingsInterface_get, 0, 0, RatchetRelay\\Cluster\\ClusterSettings, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxFrameBytes, 0, 1, RatchetRelay\\Cluster\\SettingResult, 0)
	ZEND_ARG_TYPE_INFO(0, bytes, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxInflightAppends, 0, 1, RatchetRelay\\Cluster\\SettingResult, 0)
	ZEND_ARG_TYPE_INFO(0, appends, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMinVoters, 0, 1, RatchetRelay\\Cluster\\SettingResult, 0)
	ZEND_ARG_TYPE_INFO(0, voters, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxGroups, 0, 1, RatchetRelay\\Cluster\\SettingResult, 0)
	ZEND_ARG_TYPE_INFO(0, groups, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_Settings___construct arginfo_class_RatchetRelay_Messaging_MessageId___construct

#define arginfo_class_RatchetRelay_Cluster_Settings_get arginfo_class_RatchetRelay_Cluster_SettingsInterface_get

#define arginfo_class_RatchetRelay_Cluster_Settings_setMaxFrameBytes arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxFrameBytes

#define arginfo_class_RatchetRelay_Cluster_Settings_setMaxInflightAppends arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxInflightAppends

#define arginfo_class_RatchetRelay_Cluster_Settings_setMinVoters arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMinVoters

#define arginfo_class_RatchetRelay_Cluster_Settings_setMaxGroups arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxGroups

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_SettingResult___construct, 0, 0, 1)
	ZEND_ARG_TYPE_INFO(0, restartRequired, _IS_BOOL, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_SettingResult_isRestartRequired arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterSettings___construct, 0, 0, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxFrameBytes, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxInflightAppends, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, minVoters, IS_LONG, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, maxGroups, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Cluster_ClusterSettings_defaults arginfo_class_RatchetRelay_Cluster_SettingsInterface_get

#define arginfo_class_RatchetRelay_Cluster_ClusterSettings_maxFrameBytes arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Cluster_ClusterSettings_maxInflightAppends arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Cluster_ClusterSettings_minVoters arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Cluster_ClusterSettings_maxGroups arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterFounder___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, nodes, IS_ARRAY, 0)
	ZEND_ARG_OBJ_INFO(0, tls, RatchetRelay\\TlsConfig, 0)
	ZEND_ARG_TYPE_INFO(0, serverIdentity, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, voters, IS_LONG, 0, "3")
	ZEND_ARG_OBJ_INFO_WITH_DEFAULT_VALUE(0, settings, RatchetRelay\\Cluster\\ClusterSettings, 1, "null")
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, timeoutMs, IS_LONG, 0, "10000")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Cluster_ClusterFounder_found, 0, 0, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, waitMs, IS_LONG, 0, "60000")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_register, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, files, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_registerFiles, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, paths, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_list, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_get, 0, 1, RatchetRelay\\Extension\\Protobuf\\ProtobufSchema, 1)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, version, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_deprecate, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_retire arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_deprecate

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_purge arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_deprecate

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_compileAccepted, 0, 1, RatchetRelay\\Extension\\Protobuf\\CompiledSchema, 1)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
ZEND_END_ARG_INFO()

#if defined(HAVE_RATCHET_PROTOBUF)
ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas___construct, 0, 0, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_register, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, files, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_registerFiles, 0, 3, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, paths, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_list, 0, 1, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_get, 0, 1, RatchetRelay\\Extension\\Protobuf\\ProtobufSchema, 1)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO_WITH_DEFAULT_VALUE(0, version, IS_LONG, 1, "null")
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_deprecate, 0, 2, IS_VOID, 0)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_retire arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_deprecate

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_purge arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_deprecate

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_compileAccepted, 0, 1, RatchetRelay\\Extension\\Protobuf\\CompiledSchema, 1)
	ZEND_ARG_TYPE_INFO(0, topic, IS_STRING, 0)
ZEND_END_ARG_INFO()
#endif

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, state, RatchetRelay\\Extension\\Protobuf\\SchemaState, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion_version arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion_state, 0, 0, RatchetRelay\\Extension\\Protobuf\\SchemaState, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema___construct, 0, 0, 4)
	ZEND_ARG_TYPE_INFO(0, version, IS_LONG, 0)
	ZEND_ARG_OBJ_INFO(0, state, RatchetRelay\\Extension\\Protobuf\\SchemaState, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, files, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_version arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_state arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion_state

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_rootMessage arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_files arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#if defined(HAVE_RATCHET_PROTOBUF)
#define arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema___construct arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas___construct

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_compile, 0, 2, RatchetRelay\\Extension\\Protobuf\\CompiledSchema, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, files, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_compileFiles, 0, 2, RatchetRelay\\Extension\\Protobuf\\CompiledSchema, 0)
	ZEND_ARG_TYPE_INFO(0, rootMessage, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, paths, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_compileVersions, 0, 1, RatchetRelay\\Extension\\Protobuf\\CompiledSchema, 0)
	ZEND_ARG_TYPE_INFO(0, schemas, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_validate, 0, 1, RatchetRelay\\Extension\\Protobuf\\MessageViolation, 1)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_rootMessage, 0, 0, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_TYPE_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_versions, 0, 0, IS_ARRAY, 0)
ZEND_END_ARG_INFO()
#endif

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation___construct, 0, 0, 5)
	ZEND_ARG_OBJ_INFO(0, code, RatchetRelay\\Extension\\Protobuf\\ViolationCode, 0)
	ZEND_ARG_TYPE_INFO(0, field, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, path, IS_ARRAY, 0)
	ZEND_ARG_TYPE_INFO(0, offset, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_code, 0, 0, RatchetRelay\\Extension\\Protobuf\\ViolationCode, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_field arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_path arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

#define arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_offset arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_text arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_ConnectionException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_TlsException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_ServerException___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, errorCode, RatchetRelay\\Exception\\ErrorCode, 0)
	ZEND_ARG_TYPE_INFO(0, rawCode, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_ServerException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Exception_ServerException_errorCode, 0, 0, RatchetRelay\\Exception\\ErrorCode, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_ServerException_rawCode arginfo_class_RatchetRelay_NodeAddress_port

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_RejectedException___construct, 0, 0, 4)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, extension, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, extensionCode, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_RejectedException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_RejectedException_extension arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_RejectedException_extensionCode arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Exception_RejectedException_text arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_SubscriptionEndedException___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, errorCode, RatchetRelay\\Exception\\ErrorCode, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_SubscriptionEndedException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_WITH_RETURN_OBJ_INFO_EX(arginfo_class_RatchetRelay_Exception_SubscriptionEndedException_errorCode, 0, 0, RatchetRelay\\Exception\\ErrorCode, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_StaleVersionException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_CreatedButNotReadException___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topicName, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, topicId, IS_LONG, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_topicName arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_topicId arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Exception_ChangePendingException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_FoundingIncompleteException___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, committedNodes, IS_ARRAY, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_FoundingIncompleteException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_FoundingIncompleteException_committedNodes arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException___construct, 0, 0, 3)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, group, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, leader, RatchetRelay\\Cluster\\\116odeInfo, 1)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException_group arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException_leader arginfo_class_RatchetRelay_Cluster_DataGroupInfo_leader

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_NodeHoldsMemberListException___construct, 0, 0, 2)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_OBJ_INFO(0, node, RatchetRelay\\\116odeAddress, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_NodeHoldsMemberListException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_NodeHoldsMemberListException_node arginfo_class_RatchetRelay_Cluster_NodeInfo_address

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_ExtensionCommandException___construct, 0, 0, 5)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, extension, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, op, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, commandCode, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, text, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_ExtensionCommandException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_ExtensionCommandException_extension arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_ExtensionCommandException_op arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_ExtensionCommandException_commandCode arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Exception_ExtensionCommandException_text arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_BEGIN_ARG_INFO_EX(arginfo_class_RatchetRelay_Exception_SchemaCompileException___construct, 0, 0, 6)
	ZEND_ARG_TYPE_INFO(0, message, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, sourceFile, IS_STRING, 1)
	ZEND_ARG_TYPE_INFO(0, sourceLine, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, sourceColumn, IS_LONG, 0)
	ZEND_ARG_TYPE_INFO(0, subject, IS_STRING, 0)
	ZEND_ARG_TYPE_INFO(0, reason, IS_STRING, 0)
ZEND_END_ARG_INFO()

#define arginfo_class_RatchetRelay_Exception_SchemaCompileException_isRetryable arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered

#define arginfo_class_RatchetRelay_Exception_SchemaCompileException_sourceFile arginfo_class_RatchetRelay_Admin_TopicOptions_group

#define arginfo_class_RatchetRelay_Exception_SchemaCompileException_sourceLine arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Exception_SchemaCompileException_sourceColumn arginfo_class_RatchetRelay_NodeAddress_port

#define arginfo_class_RatchetRelay_Exception_SchemaCompileException_subject arginfo_class_RatchetRelay_TlsConfig_certFile

#define arginfo_class_RatchetRelay_Exception_SchemaCompileException_reason arginfo_class_RatchetRelay_TlsConfig_certFile

ZEND_METHOD(RatchetRelay_Client, __construct);
ZEND_METHOD(RatchetRelay_Client, send);
ZEND_METHOD(RatchetRelay_Client, subscribe);
ZEND_METHOD(RatchetRelay_Client, serverLimits);
ZEND_METHOD(RatchetRelay_Client, admin);
ZEND_METHOD(RatchetRelay_Client, cluster);
ZEND_METHOD(RatchetRelay_Client, close);
ZEND_METHOD(RatchetRelay_TlsConfig, __construct);
ZEND_METHOD(RatchetRelay_TlsConfig, certFile);
ZEND_METHOD(RatchetRelay_TlsConfig, keyFile);
ZEND_METHOD(RatchetRelay_TlsConfig, caFile);
ZEND_METHOD(RatchetRelay_NodeAddress, __construct);
ZEND_METHOD(RatchetRelay_NodeAddress, parse);
ZEND_METHOD(RatchetRelay_NodeAddress, __toString);
ZEND_METHOD(RatchetRelay_NodeAddress, host);
ZEND_METHOD(RatchetRelay_NodeAddress, port);
ZEND_METHOD(RatchetRelay_ServerLimits, __construct);
ZEND_METHOD(RatchetRelay_ServerLimits, maxMessageBytes);
ZEND_METHOD(RatchetRelay_ServerLimits, maxFrameBytes);
ZEND_METHOD(RatchetRelay_ServerLimits, transactionMaxBytes);
ZEND_METHOD(RatchetRelay_ServerLimits, transactionMaxMessages);
ZEND_METHOD(RatchetRelay_ServerLimits, transactionTimeoutMs);
ZEND_METHOD(RatchetRelay_ServerLimits, maxInFlight);
ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, __construct);
ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, id);
ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, value);
ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, headers);
ZEND_METHOD(RatchetRelay_Messaging_OutgoingMessage, header);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, __construct);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, random);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromParts);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromBytes);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, fromUuid);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, toBytes);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, toUuid);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, equals);
ZEND_METHOD(RatchetRelay_Messaging_MessageId, __toString);
ZEND_METHOD(RatchetRelay_Messaging_Subscription, __construct);
ZEND_METHOD(RatchetRelay_Messaging_Subscription, take);
ZEND_METHOD(RatchetRelay_Messaging_Subscription, seek);
ZEND_METHOD(RatchetRelay_Messaging_Subscription, topic);
ZEND_METHOD(RatchetRelay_Messaging_Subscription, name);
ZEND_METHOD(RatchetRelay_Messaging_Subscription, close);
ZEND_METHOD(RatchetRelay_Messaging_Batch, __construct);
ZEND_METHOD(RatchetRelay_Messaging_Batch, messages);
ZEND_METHOD(RatchetRelay_Messaging_Batch, ack);
ZEND_METHOD(RatchetRelay_Messaging_Batch, ackTo);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, __construct);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, sequence);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, commitTime);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, messageId);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, value);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, schemaVersion);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, isRedelivered);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, headers);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, header);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, isTransactionStart);
ZEND_METHOD(RatchetRelay_Messaging_IncomingMessage, isTransactionEnd);
ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, __construct);
ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, earliest);
ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, latest);
ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, sequence);
ZEND_METHOD(RatchetRelay_Messaging_SeekPosition, time);
ZEND_METHOD(RatchetRelay_Messaging_SubscribeOptions, __construct);
ZEND_METHOD(RatchetRelay_Messaging_SubscribeOptions, batchMaxMessages);
ZEND_METHOD(RatchetRelay_Messaging_SubscribeOptions, batchMaxBytes);
ZEND_METHOD(RatchetRelay_Messaging_SubscribeOptions, start);
ZEND_METHOD(RatchetRelay_Admin_Admin, __construct);
ZEND_METHOD(RatchetRelay_Admin_Admin, topics);
ZEND_METHOD(RatchetRelay_Admin_Admin, acls);
ZEND_METHOD(RatchetRelay_Admin_Admin, extensions);
ZEND_METHOD(RatchetRelay_Admin_Topics, __construct);
ZEND_METHOD(RatchetRelay_Admin_Topics, create);
ZEND_METHOD(RatchetRelay_Admin_Topics, get);
ZEND_METHOD(RatchetRelay_Admin_Topics, list);
ZEND_METHOD(RatchetRelay_Admin_Topics, update);
ZEND_METHOD(RatchetRelay_Admin_Topics, previewUpdate);
ZEND_METHOD(RatchetRelay_Admin_Topics, delete);
ZEND_METHOD(RatchetRelay_Admin_Topics, previewDelete);
ZEND_METHOD(RatchetRelay_Admin_Topics, changeExtensions);
ZEND_METHOD(RatchetRelay_Admin_Topics, previewExtensions);
ZEND_METHOD(RatchetRelay_Admin_Topics, sample);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, __construct);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, partitions);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, maxMessageBytes);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, segmentBytes);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, retention);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, encryption);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, group);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, isNewGroup);
ZEND_METHOD(RatchetRelay_Admin_TopicOptions, extensions);
ZEND_METHOD(RatchetRelay_Admin_Retention, __construct);
ZEND_METHOD(RatchetRelay_Admin_Retention, ofMillis);
ZEND_METHOD(RatchetRelay_Admin_Retention, forever);
ZEND_METHOD(RatchetRelay_Admin_Retention, serverDefault);
ZEND_METHOD(RatchetRelay_Admin_Retention, milliseconds);
ZEND_METHOD(RatchetRelay_Admin_Retention, isForever);
ZEND_METHOD(RatchetRelay_Admin_Retention, isServerDefault);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, __construct);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, name);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, id);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, group);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, partitions);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, maxMessageBytes);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, segmentBytes);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, retention);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, messageCount);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, isEncrypted);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, settingsVersion);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, extensionVersion);
ZEND_METHOD(RatchetRelay_Admin_TopicInfo, extensions);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, __construct);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, topic);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, expectedVersion);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, retention);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, maxMessageBytes);
ZEND_METHOD(RatchetRelay_Admin_TopicChange, segmentBytes);
ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, __construct);
ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, topic);
ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, expectedVersion);
ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, enable);
ZEND_METHOD(RatchetRelay_Admin_ExtensionChange, disable);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, __construct);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, topicId);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, settingsVersion);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, changed);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, reductions);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, oldRetention);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, newRetention);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, oldMaxMessageBytes);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, newMaxMessageBytes);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, oldSegmentBytes);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, newSegmentBytes);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, removedFiles);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, removedBytes);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, removedMessages);
ZEND_METHOD(RatchetRelay_Admin_UpdateImpact, isMeasured);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, __construct);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, topicId);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, partitions);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, messageCount);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, bytes);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, aclRules);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, activeConsumers);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, cursors);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, stagedTransactions);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, preparedTransactions);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, deletedGroup);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, deletedGroupBytes);
ZEND_METHOD(RatchetRelay_Admin_DeleteImpact, isMeasured);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, __construct);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, topicId);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, extensionVersion);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, added);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, removed);
ZEND_METHOD(RatchetRelay_Admin_ExtensionImpact, enabledCount);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, __construct);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, sequence);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, commitTime);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, messageId);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, value);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, valueSize);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, schemaVersion);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, headers);
ZEND_METHOD(RatchetRelay_Admin_SampledMessage, header);
ZEND_METHOD(RatchetRelay_Admin_Acls, __construct);
ZEND_METHOD(RatchetRelay_Admin_Acls, list);
ZEND_METHOD(RatchetRelay_Admin_Acls, change);
ZEND_METHOD(RatchetRelay_Admin_AclTable, __construct);
ZEND_METHOD(RatchetRelay_Admin_AclTable, version);
ZEND_METHOD(RatchetRelay_Admin_AclTable, rules);
ZEND_METHOD(RatchetRelay_Admin_AclRule, __construct);
ZEND_METHOD(RatchetRelay_Admin_AclRule, principalPattern);
ZEND_METHOD(RatchetRelay_Admin_AclRule, topicPattern);
ZEND_METHOD(RatchetRelay_Admin_AclRule, actions);
ZEND_METHOD(RatchetRelay_Admin_AclChange, __construct);
ZEND_METHOD(RatchetRelay_Admin_AclChange, grant);
ZEND_METHOD(RatchetRelay_Admin_AclChange, revoke);
ZEND_METHOD(RatchetRelay_Admin_AclChange, removePrincipal);
ZEND_METHOD(RatchetRelay_Admin_Extensions, __construct);
ZEND_METHOD(RatchetRelay_Admin_Extensions, call);
ZEND_METHOD(RatchetRelay_Admin_Extensions, protobuf);
ZEND_METHOD(RatchetRelay_Admin_ExtensionReply, __construct);
ZEND_METHOD(RatchetRelay_Admin_ExtensionReply, code);
ZEND_METHOD(RatchetRelay_Admin_ExtensionReply, text);
ZEND_METHOD(RatchetRelay_Admin_ExtensionReply, body);
ZEND_METHOD(RatchetRelay_Cluster_Cluster, __construct);
ZEND_METHOD(RatchetRelay_Cluster_Cluster, nodes);
ZEND_METHOD(RatchetRelay_Cluster_Cluster, groups);
ZEND_METHOD(RatchetRelay_Cluster_Cluster, settings);
ZEND_METHOD(RatchetRelay_Cluster_Cluster, health);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, __construct);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, list);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, health);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, add);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, addReadOnly);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, promote);
ZEND_METHOD(RatchetRelay_Cluster_Nodes, remove);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, __construct);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, id);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, address);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, isVoting);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, isReadOnly);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, isAnsweringNode);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, health);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, healthReportAgeMs);
ZEND_METHOD(RatchetRelay_Cluster_NodeInfo, isGroupNotOpen);
ZEND_METHOD(RatchetRelay_Cluster_NodeHealth, __construct);
ZEND_METHOD(RatchetRelay_Cluster_NodeHealth, state);
ZEND_METHOD(RatchetRelay_Cluster_NodeHealth, reasons);
ZEND_METHOD(RatchetRelay_Cluster_NodeHealth, unknownReasonBits);
ZEND_METHOD(RatchetRelay_Cluster_ClusterHealth, __construct);
ZEND_METHOD(RatchetRelay_Cluster_ClusterHealth, worstState);
ZEND_METHOD(RatchetRelay_Cluster_ClusterHealth, nodes);
ZEND_METHOD(RatchetRelay_Cluster_DataGroups, __construct);
ZEND_METHOD(RatchetRelay_Cluster_DataGroups, list);
ZEND_METHOD(RatchetRelay_Cluster_DataGroups, transferLeader);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, __construct);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, name);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, leader);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, members);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, voters);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, learners);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, topicCount);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, txlogBytes);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, zoneFilter);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, tagFilters);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, isClusterGroup);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, isDefaultGroup);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, isDegraded);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, isHostedByAnsweringNode);
ZEND_METHOD(RatchetRelay_Cluster_DataGroupInfo, isLeaderTransferRunning);
ZEND_METHOD(RatchetRelay_Cluster_Settings, __construct);
ZEND_METHOD(RatchetRelay_Cluster_Settings, get);
ZEND_METHOD(RatchetRelay_Cluster_Settings, setMaxFrameBytes);
ZEND_METHOD(RatchetRelay_Cluster_Settings, setMaxInflightAppends);
ZEND_METHOD(RatchetRelay_Cluster_Settings, setMinVoters);
ZEND_METHOD(RatchetRelay_Cluster_Settings, setMaxGroups);
ZEND_METHOD(RatchetRelay_Cluster_SettingResult, __construct);
ZEND_METHOD(RatchetRelay_Cluster_SettingResult, isRestartRequired);
ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, __construct);
ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, defaults);
ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, maxFrameBytes);
ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, maxInflightAppends);
ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, minVoters);
ZEND_METHOD(RatchetRelay_Cluster_ClusterSettings, maxGroups);
ZEND_METHOD(RatchetRelay_Cluster_ClusterFounder, __construct);
ZEND_METHOD(RatchetRelay_Cluster_ClusterFounder, found);
#if defined(HAVE_RATCHET_PROTOBUF)
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, __construct);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, register);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, registerFiles);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, list);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, get);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, deprecate);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, retire);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, purge);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchemas, compileAccepted);
#endif
ZEND_METHOD(RatchetRelay_Extension_Protobuf_SchemaVersion, __construct);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_SchemaVersion, version);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_SchemaVersion, state);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchema, __construct);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchema, version);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchema, state);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchema, rootMessage);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_ProtobufSchema, files);
#if defined(HAVE_RATCHET_PROTOBUF)
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, __construct);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, compile);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, compileFiles);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, compileVersions);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, validate);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, rootMessage);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_CompiledSchema, versions);
#endif
ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, __construct);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, code);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, field);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, path);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, offset);
ZEND_METHOD(RatchetRelay_Extension_Protobuf_MessageViolation, text);
ZEND_METHOD(RatchetRelay_Exception_ConnectionException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_TlsException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_ServerException, __construct);
ZEND_METHOD(RatchetRelay_Exception_ServerException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_ServerException, errorCode);
ZEND_METHOD(RatchetRelay_Exception_ServerException, rawCode);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, __construct);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, extension);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, extensionCode);
ZEND_METHOD(RatchetRelay_Exception_RejectedException, text);
ZEND_METHOD(RatchetRelay_Exception_SubscriptionEndedException, __construct);
ZEND_METHOD(RatchetRelay_Exception_SubscriptionEndedException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_SubscriptionEndedException, errorCode);
ZEND_METHOD(RatchetRelay_Exception_StaleVersionException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, __construct);
ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, topicName);
ZEND_METHOD(RatchetRelay_Exception_CreatedButNotReadException, topicId);
ZEND_METHOD(RatchetRelay_Exception_ChangePendingException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_FoundingIncompleteException, __construct);
ZEND_METHOD(RatchetRelay_Exception_FoundingIncompleteException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_FoundingIncompleteException, committedNodes);
ZEND_METHOD(RatchetRelay_Exception_LeaderTransferFailedException, __construct);
ZEND_METHOD(RatchetRelay_Exception_LeaderTransferFailedException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_LeaderTransferFailedException, group);
ZEND_METHOD(RatchetRelay_Exception_LeaderTransferFailedException, leader);
ZEND_METHOD(RatchetRelay_Exception_NodeHoldsMemberListException, __construct);
ZEND_METHOD(RatchetRelay_Exception_NodeHoldsMemberListException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_NodeHoldsMemberListException, node);
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, __construct);
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, extension);
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, op);
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, commandCode);
ZEND_METHOD(RatchetRelay_Exception_ExtensionCommandException, text);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, __construct);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, isRetryable);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, sourceFile);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, sourceLine);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, sourceColumn);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, subject);
ZEND_METHOD(RatchetRelay_Exception_SchemaCompileException, reason);

static const zend_function_entry class_RatchetRelay_ClientInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("send", NULL, arginfo_class_RatchetRelay_ClientInterface_send, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("send", NULL, arginfo_class_RatchetRelay_ClientInterface_send, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("subscribe", NULL, arginfo_class_RatchetRelay_ClientInterface_subscribe, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("subscribe", NULL, arginfo_class_RatchetRelay_ClientInterface_subscribe, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("serverLimits", NULL, arginfo_class_RatchetRelay_ClientInterface_serverLimits, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("serverLimits", NULL, arginfo_class_RatchetRelay_ClientInterface_serverLimits, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("admin", NULL, arginfo_class_RatchetRelay_ClientInterface_admin, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("admin", NULL, arginfo_class_RatchetRelay_ClientInterface_admin, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("cluster", NULL, arginfo_class_RatchetRelay_ClientInterface_cluster, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("cluster", NULL, arginfo_class_RatchetRelay_ClientInterface_cluster, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("close", NULL, arginfo_class_RatchetRelay_ClientInterface_close, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("close", NULL, arginfo_class_RatchetRelay_ClientInterface_close, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Client_methods[] = {
	ZEND_ME(RatchetRelay_Client, __construct, arginfo_class_RatchetRelay_Client___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, send, arginfo_class_RatchetRelay_Client_send, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, subscribe, arginfo_class_RatchetRelay_Client_subscribe, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, serverLimits, arginfo_class_RatchetRelay_Client_serverLimits, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, admin, arginfo_class_RatchetRelay_Client_admin, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, cluster, arginfo_class_RatchetRelay_Client_cluster, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Client, close, arginfo_class_RatchetRelay_Client_close, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_TlsConfig_methods[] = {
	ZEND_ME(RatchetRelay_TlsConfig, __construct, arginfo_class_RatchetRelay_TlsConfig___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_TlsConfig, certFile, arginfo_class_RatchetRelay_TlsConfig_certFile, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_TlsConfig, keyFile, arginfo_class_RatchetRelay_TlsConfig_keyFile, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_TlsConfig, caFile, arginfo_class_RatchetRelay_TlsConfig_caFile, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_NodeAddress_methods[] = {
	ZEND_ME(RatchetRelay_NodeAddress, __construct, arginfo_class_RatchetRelay_NodeAddress___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_NodeAddress, parse, arginfo_class_RatchetRelay_NodeAddress_parse, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_NodeAddress, __toString, arginfo_class_RatchetRelay_NodeAddress___toString, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_NodeAddress, host, arginfo_class_RatchetRelay_NodeAddress_host, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_NodeAddress, port, arginfo_class_RatchetRelay_NodeAddress_port, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_ServerLimits_methods[] = {
	ZEND_ME(RatchetRelay_ServerLimits, __construct, arginfo_class_RatchetRelay_ServerLimits___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_ServerLimits, maxMessageBytes, arginfo_class_RatchetRelay_ServerLimits_maxMessageBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_ServerLimits, maxFrameBytes, arginfo_class_RatchetRelay_ServerLimits_maxFrameBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_ServerLimits, transactionMaxBytes, arginfo_class_RatchetRelay_ServerLimits_transactionMaxBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_ServerLimits, transactionMaxMessages, arginfo_class_RatchetRelay_ServerLimits_transactionMaxMessages, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_ServerLimits, transactionTimeoutMs, arginfo_class_RatchetRelay_ServerLimits_transactionTimeoutMs, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_ServerLimits, maxInFlight, arginfo_class_RatchetRelay_ServerLimits_maxInFlight, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_OutgoingMessage_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_OutgoingMessage, __construct, arginfo_class_RatchetRelay_Messaging_OutgoingMessage___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_OutgoingMessage, id, arginfo_class_RatchetRelay_Messaging_OutgoingMessage_id, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_OutgoingMessage, value, arginfo_class_RatchetRelay_Messaging_OutgoingMessage_value, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_OutgoingMessage, headers, arginfo_class_RatchetRelay_Messaging_OutgoingMessage_headers, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_OutgoingMessage, header, arginfo_class_RatchetRelay_Messaging_OutgoingMessage_header, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_MessageId_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_MessageId, __construct, arginfo_class_RatchetRelay_Messaging_MessageId___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Messaging_MessageId, random, arginfo_class_RatchetRelay_Messaging_MessageId_random, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, fromParts, arginfo_class_RatchetRelay_Messaging_MessageId_fromParts, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, fromBytes, arginfo_class_RatchetRelay_Messaging_MessageId_fromBytes, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, fromUuid, arginfo_class_RatchetRelay_Messaging_MessageId_fromUuid, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, toBytes, arginfo_class_RatchetRelay_Messaging_MessageId_toBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, toUuid, arginfo_class_RatchetRelay_Messaging_MessageId_toUuid, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, equals, arginfo_class_RatchetRelay_Messaging_MessageId_equals, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_MessageId, __toString, arginfo_class_RatchetRelay_Messaging_MessageId___toString, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_Subscription_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_Subscription, __construct, arginfo_class_RatchetRelay_Messaging_Subscription___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Messaging_Subscription, take, arginfo_class_RatchetRelay_Messaging_Subscription_take, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_Subscription, seek, arginfo_class_RatchetRelay_Messaging_Subscription_seek, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_Subscription, topic, arginfo_class_RatchetRelay_Messaging_Subscription_topic, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_Subscription, name, arginfo_class_RatchetRelay_Messaging_Subscription_name, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_Subscription, close, arginfo_class_RatchetRelay_Messaging_Subscription_close, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_Batch_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_Batch, __construct, arginfo_class_RatchetRelay_Messaging_Batch___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Messaging_Batch, messages, arginfo_class_RatchetRelay_Messaging_Batch_messages, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_Batch, ack, arginfo_class_RatchetRelay_Messaging_Batch_ack, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_Batch, ackTo, arginfo_class_RatchetRelay_Messaging_Batch_ackTo, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_IncomingMessage_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, __construct, arginfo_class_RatchetRelay_Messaging_IncomingMessage___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, sequence, arginfo_class_RatchetRelay_Messaging_IncomingMessage_sequence, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, commitTime, arginfo_class_RatchetRelay_Messaging_IncomingMessage_commitTime, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, messageId, arginfo_class_RatchetRelay_Messaging_IncomingMessage_messageId, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, value, arginfo_class_RatchetRelay_Messaging_IncomingMessage_value, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, schemaVersion, arginfo_class_RatchetRelay_Messaging_IncomingMessage_schemaVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, isRedelivered, arginfo_class_RatchetRelay_Messaging_IncomingMessage_isRedelivered, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, headers, arginfo_class_RatchetRelay_Messaging_IncomingMessage_headers, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, header, arginfo_class_RatchetRelay_Messaging_IncomingMessage_header, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, isTransactionStart, arginfo_class_RatchetRelay_Messaging_IncomingMessage_isTransactionStart, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_IncomingMessage, isTransactionEnd, arginfo_class_RatchetRelay_Messaging_IncomingMessage_isTransactionEnd, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_SeekPosition_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_SeekPosition, __construct, arginfo_class_RatchetRelay_Messaging_SeekPosition___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Messaging_SeekPosition, earliest, arginfo_class_RatchetRelay_Messaging_SeekPosition_earliest, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_SeekPosition, latest, arginfo_class_RatchetRelay_Messaging_SeekPosition_latest, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_SeekPosition, sequence, arginfo_class_RatchetRelay_Messaging_SeekPosition_sequence, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Messaging_SeekPosition, time, arginfo_class_RatchetRelay_Messaging_SeekPosition_time, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Messaging_SubscribeOptions_methods[] = {
	ZEND_ME(RatchetRelay_Messaging_SubscribeOptions, __construct, arginfo_class_RatchetRelay_Messaging_SubscribeOptions___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_SubscribeOptions, batchMaxMessages, arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxMessages, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_SubscribeOptions, batchMaxBytes, arginfo_class_RatchetRelay_Messaging_SubscribeOptions_batchMaxBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Messaging_SubscribeOptions, start, arginfo_class_RatchetRelay_Messaging_SubscribeOptions_start, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AdminInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("topics", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_topics, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("topics", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_topics, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("acls", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_acls, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("acls", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_acls, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("extensions", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_extensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("extensions", NULL, arginfo_class_RatchetRelay_Admin_AdminInterface_extensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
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
	ZEND_RAW_FENTRY("create", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_create, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("update", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_update, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("update", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_update, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("previewUpdate", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewUpdate, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("previewUpdate", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewUpdate, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("delete", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_delete, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("delete", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_delete, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("previewDelete", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewDelete, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("previewDelete", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewDelete, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("changeExtensions", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("changeExtensions", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_changeExtensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("previewExtensions", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewExtensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("previewExtensions", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_previewExtensions, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("sample", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_sample, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("sample", NULL, arginfo_class_RatchetRelay_Admin_TopicsInterface_sample, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Topics_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Topics, __construct, arginfo_class_RatchetRelay_Admin_Topics___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Topics, create, arginfo_class_RatchetRelay_Admin_Topics_create, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, get, arginfo_class_RatchetRelay_Admin_Topics_get, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, list, arginfo_class_RatchetRelay_Admin_Topics_list, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, update, arginfo_class_RatchetRelay_Admin_Topics_update, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, previewUpdate, arginfo_class_RatchetRelay_Admin_Topics_previewUpdate, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, delete, arginfo_class_RatchetRelay_Admin_Topics_delete, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, previewDelete, arginfo_class_RatchetRelay_Admin_Topics_previewDelete, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, changeExtensions, arginfo_class_RatchetRelay_Admin_Topics_changeExtensions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, previewExtensions, arginfo_class_RatchetRelay_Admin_Topics_previewExtensions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Topics, sample, arginfo_class_RatchetRelay_Admin_Topics_sample, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicOptions_methods[] = {
	ZEND_ME(RatchetRelay_Admin_TopicOptions, __construct, arginfo_class_RatchetRelay_Admin_TopicOptions___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, partitions, arginfo_class_RatchetRelay_Admin_TopicOptions_partitions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, maxMessageBytes, arginfo_class_RatchetRelay_Admin_TopicOptions_maxMessageBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, segmentBytes, arginfo_class_RatchetRelay_Admin_TopicOptions_segmentBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, retention, arginfo_class_RatchetRelay_Admin_TopicOptions_retention, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, encryption, arginfo_class_RatchetRelay_Admin_TopicOptions_encryption, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, group, arginfo_class_RatchetRelay_Admin_TopicOptions_group, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, isNewGroup, arginfo_class_RatchetRelay_Admin_TopicOptions_isNewGroup, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicOptions, extensions, arginfo_class_RatchetRelay_Admin_TopicOptions_extensions, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Retention_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Retention, __construct, arginfo_class_RatchetRelay_Admin_Retention___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Retention, ofMillis, arginfo_class_RatchetRelay_Admin_Retention_ofMillis, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Admin_Retention, forever, arginfo_class_RatchetRelay_Admin_Retention_forever, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Admin_Retention, serverDefault, arginfo_class_RatchetRelay_Admin_Retention_serverDefault, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Admin_Retention, milliseconds, arginfo_class_RatchetRelay_Admin_Retention_milliseconds, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Retention, isForever, arginfo_class_RatchetRelay_Admin_Retention_isForever, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Retention, isServerDefault, arginfo_class_RatchetRelay_Admin_Retention_isServerDefault, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicInfo_methods[] = {
	ZEND_ME(RatchetRelay_Admin_TopicInfo, __construct, arginfo_class_RatchetRelay_Admin_TopicInfo___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, name, arginfo_class_RatchetRelay_Admin_TopicInfo_name, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, id, arginfo_class_RatchetRelay_Admin_TopicInfo_id, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, group, arginfo_class_RatchetRelay_Admin_TopicInfo_group, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, partitions, arginfo_class_RatchetRelay_Admin_TopicInfo_partitions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, maxMessageBytes, arginfo_class_RatchetRelay_Admin_TopicInfo_maxMessageBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, segmentBytes, arginfo_class_RatchetRelay_Admin_TopicInfo_segmentBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, retention, arginfo_class_RatchetRelay_Admin_TopicInfo_retention, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, messageCount, arginfo_class_RatchetRelay_Admin_TopicInfo_messageCount, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, isEncrypted, arginfo_class_RatchetRelay_Admin_TopicInfo_isEncrypted, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, settingsVersion, arginfo_class_RatchetRelay_Admin_TopicInfo_settingsVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, extensionVersion, arginfo_class_RatchetRelay_Admin_TopicInfo_extensionVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicInfo, extensions, arginfo_class_RatchetRelay_Admin_TopicInfo_extensions, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_TopicChange_methods[] = {
	ZEND_ME(RatchetRelay_Admin_TopicChange, __construct, arginfo_class_RatchetRelay_Admin_TopicChange___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicChange, topic, arginfo_class_RatchetRelay_Admin_TopicChange_topic, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicChange, expectedVersion, arginfo_class_RatchetRelay_Admin_TopicChange_expectedVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicChange, retention, arginfo_class_RatchetRelay_Admin_TopicChange_retention, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicChange, maxMessageBytes, arginfo_class_RatchetRelay_Admin_TopicChange_maxMessageBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_TopicChange, segmentBytes, arginfo_class_RatchetRelay_Admin_TopicChange_segmentBytes, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionChange_methods[] = {
	ZEND_ME(RatchetRelay_Admin_ExtensionChange, __construct, arginfo_class_RatchetRelay_Admin_ExtensionChange___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionChange, topic, arginfo_class_RatchetRelay_Admin_ExtensionChange_topic, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionChange, expectedVersion, arginfo_class_RatchetRelay_Admin_ExtensionChange_expectedVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionChange, enable, arginfo_class_RatchetRelay_Admin_ExtensionChange_enable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionChange, disable, arginfo_class_RatchetRelay_Admin_ExtensionChange_disable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_UpdateImpact_methods[] = {
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, __construct, arginfo_class_RatchetRelay_Admin_UpdateImpact___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, topicId, arginfo_class_RatchetRelay_Admin_UpdateImpact_topicId, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, settingsVersion, arginfo_class_RatchetRelay_Admin_UpdateImpact_settingsVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, changed, arginfo_class_RatchetRelay_Admin_UpdateImpact_changed, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, reductions, arginfo_class_RatchetRelay_Admin_UpdateImpact_reductions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, oldRetention, arginfo_class_RatchetRelay_Admin_UpdateImpact_oldRetention, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, newRetention, arginfo_class_RatchetRelay_Admin_UpdateImpact_newRetention, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, oldMaxMessageBytes, arginfo_class_RatchetRelay_Admin_UpdateImpact_oldMaxMessageBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, newMaxMessageBytes, arginfo_class_RatchetRelay_Admin_UpdateImpact_newMaxMessageBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, oldSegmentBytes, arginfo_class_RatchetRelay_Admin_UpdateImpact_oldSegmentBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, newSegmentBytes, arginfo_class_RatchetRelay_Admin_UpdateImpact_newSegmentBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, removedFiles, arginfo_class_RatchetRelay_Admin_UpdateImpact_removedFiles, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, removedBytes, arginfo_class_RatchetRelay_Admin_UpdateImpact_removedBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, removedMessages, arginfo_class_RatchetRelay_Admin_UpdateImpact_removedMessages, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_UpdateImpact, isMeasured, arginfo_class_RatchetRelay_Admin_UpdateImpact_isMeasured, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_DeleteImpact_methods[] = {
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, __construct, arginfo_class_RatchetRelay_Admin_DeleteImpact___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, topicId, arginfo_class_RatchetRelay_Admin_DeleteImpact_topicId, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, partitions, arginfo_class_RatchetRelay_Admin_DeleteImpact_partitions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, messageCount, arginfo_class_RatchetRelay_Admin_DeleteImpact_messageCount, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, bytes, arginfo_class_RatchetRelay_Admin_DeleteImpact_bytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, aclRules, arginfo_class_RatchetRelay_Admin_DeleteImpact_aclRules, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, activeConsumers, arginfo_class_RatchetRelay_Admin_DeleteImpact_activeConsumers, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, cursors, arginfo_class_RatchetRelay_Admin_DeleteImpact_cursors, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, stagedTransactions, arginfo_class_RatchetRelay_Admin_DeleteImpact_stagedTransactions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, preparedTransactions, arginfo_class_RatchetRelay_Admin_DeleteImpact_preparedTransactions, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, deletedGroup, arginfo_class_RatchetRelay_Admin_DeleteImpact_deletedGroup, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, deletedGroupBytes, arginfo_class_RatchetRelay_Admin_DeleteImpact_deletedGroupBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_DeleteImpact, isMeasured, arginfo_class_RatchetRelay_Admin_DeleteImpact_isMeasured, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionImpact_methods[] = {
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, __construct, arginfo_class_RatchetRelay_Admin_ExtensionImpact___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, topicId, arginfo_class_RatchetRelay_Admin_ExtensionImpact_topicId, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, extensionVersion, arginfo_class_RatchetRelay_Admin_ExtensionImpact_extensionVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, added, arginfo_class_RatchetRelay_Admin_ExtensionImpact_added, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, removed, arginfo_class_RatchetRelay_Admin_ExtensionImpact_removed, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionImpact, enabledCount, arginfo_class_RatchetRelay_Admin_ExtensionImpact_enabledCount, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_SampledMessage_methods[] = {
	ZEND_ME(RatchetRelay_Admin_SampledMessage, __construct, arginfo_class_RatchetRelay_Admin_SampledMessage___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, sequence, arginfo_class_RatchetRelay_Admin_SampledMessage_sequence, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, commitTime, arginfo_class_RatchetRelay_Admin_SampledMessage_commitTime, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, messageId, arginfo_class_RatchetRelay_Admin_SampledMessage_messageId, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, value, arginfo_class_RatchetRelay_Admin_SampledMessage_value, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, valueSize, arginfo_class_RatchetRelay_Admin_SampledMessage_valueSize, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, schemaVersion, arginfo_class_RatchetRelay_Admin_SampledMessage_schemaVersion, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, headers, arginfo_class_RatchetRelay_Admin_SampledMessage_headers, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_SampledMessage, header, arginfo_class_RatchetRelay_Admin_SampledMessage_header, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AclsInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Admin_AclsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Admin_AclsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("change", NULL, arginfo_class_RatchetRelay_Admin_AclsInterface_change, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("change", NULL, arginfo_class_RatchetRelay_Admin_AclsInterface_change, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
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
	ZEND_ME(RatchetRelay_Admin_AclTable, version, arginfo_class_RatchetRelay_Admin_AclTable_version, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclTable, rules, arginfo_class_RatchetRelay_Admin_AclTable_rules, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_AclRule_methods[] = {
	ZEND_ME(RatchetRelay_Admin_AclRule, __construct, arginfo_class_RatchetRelay_Admin_AclRule___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclRule, principalPattern, arginfo_class_RatchetRelay_Admin_AclRule_principalPattern, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclRule, topicPattern, arginfo_class_RatchetRelay_Admin_AclRule_topicPattern, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_AclRule, actions, arginfo_class_RatchetRelay_Admin_AclRule_actions, ZEND_ACC_PUBLIC)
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
	ZEND_RAW_FENTRY("call", NULL, arginfo_class_RatchetRelay_Admin_ExtensionsInterface_call, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("protobuf", NULL, arginfo_class_RatchetRelay_Admin_ExtensionsInterface_protobuf, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("protobuf", NULL, arginfo_class_RatchetRelay_Admin_ExtensionsInterface_protobuf, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_Extensions_methods[] = {
	ZEND_ME(RatchetRelay_Admin_Extensions, __construct, arginfo_class_RatchetRelay_Admin_Extensions___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Admin_Extensions, call, arginfo_class_RatchetRelay_Admin_Extensions_call, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_Extensions, protobuf, arginfo_class_RatchetRelay_Admin_Extensions_protobuf, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Admin_ExtensionReply_methods[] = {
	ZEND_ME(RatchetRelay_Admin_ExtensionReply, __construct, arginfo_class_RatchetRelay_Admin_ExtensionReply___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionReply, code, arginfo_class_RatchetRelay_Admin_ExtensionReply_code, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionReply, text, arginfo_class_RatchetRelay_Admin_ExtensionReply_text, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Admin_ExtensionReply, body, arginfo_class_RatchetRelay_Admin_ExtensionReply_body, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_ClusterInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("nodes", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_nodes, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("nodes", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_nodes, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("groups", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_groups, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("groups", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_groups, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("settings", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_settings, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("settings", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_settings, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("health", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_health, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("health", NULL, arginfo_class_RatchetRelay_Cluster_ClusterInterface_health, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_Cluster_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_Cluster, __construct, arginfo_class_RatchetRelay_Cluster_Cluster___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Cluster_Cluster, nodes, arginfo_class_RatchetRelay_Cluster_Cluster_nodes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Cluster, groups, arginfo_class_RatchetRelay_Cluster_Cluster_groups, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Cluster, settings, arginfo_class_RatchetRelay_Cluster_Cluster_settings, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Cluster, health, arginfo_class_RatchetRelay_Cluster_Cluster_health, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_NodesInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("health", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_health, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("health", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_health, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("add", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_add, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("add", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_add, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("addReadOnly", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_addReadOnly, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("addReadOnly", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_addReadOnly, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("promote", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_promote, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("promote", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_promote, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("remove", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_remove, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("remove", NULL, arginfo_class_RatchetRelay_Cluster_NodesInterface_remove, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_Nodes_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_Nodes, __construct, arginfo_class_RatchetRelay_Cluster_Nodes___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Cluster_Nodes, list, arginfo_class_RatchetRelay_Cluster_Nodes_list, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Nodes, health, arginfo_class_RatchetRelay_Cluster_Nodes_health, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Nodes, add, arginfo_class_RatchetRelay_Cluster_Nodes_add, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Nodes, addReadOnly, arginfo_class_RatchetRelay_Cluster_Nodes_addReadOnly, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Nodes, promote, arginfo_class_RatchetRelay_Cluster_Nodes_promote, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Nodes, remove, arginfo_class_RatchetRelay_Cluster_Nodes_remove, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_NodeInfo_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, __construct, arginfo_class_RatchetRelay_Cluster_NodeInfo___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, id, arginfo_class_RatchetRelay_Cluster_NodeInfo_id, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, address, arginfo_class_RatchetRelay_Cluster_NodeInfo_address, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, isVoting, arginfo_class_RatchetRelay_Cluster_NodeInfo_isVoting, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, isReadOnly, arginfo_class_RatchetRelay_Cluster_NodeInfo_isReadOnly, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, isAnsweringNode, arginfo_class_RatchetRelay_Cluster_NodeInfo_isAnsweringNode, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, health, arginfo_class_RatchetRelay_Cluster_NodeInfo_health, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, healthReportAgeMs, arginfo_class_RatchetRelay_Cluster_NodeInfo_healthReportAgeMs, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeInfo, isGroupNotOpen, arginfo_class_RatchetRelay_Cluster_NodeInfo_isGroupNotOpen, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_NodeHealth_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_NodeHealth, __construct, arginfo_class_RatchetRelay_Cluster_NodeHealth___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeHealth, state, arginfo_class_RatchetRelay_Cluster_NodeHealth_state, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeHealth, reasons, arginfo_class_RatchetRelay_Cluster_NodeHealth_reasons, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_NodeHealth, unknownReasonBits, arginfo_class_RatchetRelay_Cluster_NodeHealth_unknownReasonBits, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_ClusterHealth_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_ClusterHealth, __construct, arginfo_class_RatchetRelay_Cluster_ClusterHealth___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterHealth, worstState, arginfo_class_RatchetRelay_Cluster_ClusterHealth_worstState, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterHealth, nodes, arginfo_class_RatchetRelay_Cluster_ClusterHealth_nodes, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_DataGroupsInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("transferLeader", NULL, arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_transferLeader, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("transferLeader", NULL, arginfo_class_RatchetRelay_Cluster_DataGroupsInterface_transferLeader, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_DataGroups_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_DataGroups, __construct, arginfo_class_RatchetRelay_Cluster_DataGroups___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Cluster_DataGroups, list, arginfo_class_RatchetRelay_Cluster_DataGroups_list, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroups, transferLeader, arginfo_class_RatchetRelay_Cluster_DataGroups_transferLeader, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_DataGroupInfo_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, __construct, arginfo_class_RatchetRelay_Cluster_DataGroupInfo___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, name, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_name, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, leader, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_leader, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, members, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_members, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, voters, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_voters, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, learners, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_learners, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, topicCount, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_topicCount, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, txlogBytes, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_txlogBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, zoneFilter, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_zoneFilter, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, tagFilters, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_tagFilters, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, isClusterGroup, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isClusterGroup, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, isDefaultGroup, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isDefaultGroup, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, isDegraded, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isDegraded, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, isHostedByAnsweringNode, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isHostedByAnsweringNode, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_DataGroupInfo, isLeaderTransferRunning, arginfo_class_RatchetRelay_Cluster_DataGroupInfo_isLeaderTransferRunning, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_SettingsInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("setMaxFrameBytes", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxFrameBytes, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("setMaxFrameBytes", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxFrameBytes, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("setMaxInflightAppends", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxInflightAppends, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("setMaxInflightAppends", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxInflightAppends, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("setMinVoters", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMinVoters, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("setMinVoters", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMinVoters, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("setMaxGroups", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxGroups, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("setMaxGroups", NULL, arginfo_class_RatchetRelay_Cluster_SettingsInterface_setMaxGroups, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_Settings_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_Settings, __construct, arginfo_class_RatchetRelay_Cluster_Settings___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Cluster_Settings, get, arginfo_class_RatchetRelay_Cluster_Settings_get, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Settings, setMaxFrameBytes, arginfo_class_RatchetRelay_Cluster_Settings_setMaxFrameBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Settings, setMaxInflightAppends, arginfo_class_RatchetRelay_Cluster_Settings_setMaxInflightAppends, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Settings, setMinVoters, arginfo_class_RatchetRelay_Cluster_Settings_setMinVoters, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_Settings, setMaxGroups, arginfo_class_RatchetRelay_Cluster_Settings_setMaxGroups, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_SettingResult_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_SettingResult, __construct, arginfo_class_RatchetRelay_Cluster_SettingResult___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_SettingResult, isRestartRequired, arginfo_class_RatchetRelay_Cluster_SettingResult_isRestartRequired, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_ClusterSettings_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_ClusterSettings, __construct, arginfo_class_RatchetRelay_Cluster_ClusterSettings___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterSettings, defaults, arginfo_class_RatchetRelay_Cluster_ClusterSettings_defaults, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterSettings, maxFrameBytes, arginfo_class_RatchetRelay_Cluster_ClusterSettings_maxFrameBytes, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterSettings, maxInflightAppends, arginfo_class_RatchetRelay_Cluster_ClusterSettings_maxInflightAppends, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterSettings, minVoters, arginfo_class_RatchetRelay_Cluster_ClusterSettings_minVoters, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterSettings, maxGroups, arginfo_class_RatchetRelay_Cluster_ClusterSettings_maxGroups, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Cluster_ClusterFounder_methods[] = {
	ZEND_ME(RatchetRelay_Cluster_ClusterFounder, __construct, arginfo_class_RatchetRelay_Cluster_ClusterFounder___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Cluster_ClusterFounder, found, arginfo_class_RatchetRelay_Cluster_ClusterFounder_found, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("register", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_register, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("register", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_register, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("registerFiles", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_registerFiles, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("registerFiles", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_registerFiles, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("list", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_list, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("get", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_get, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("deprecate", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_deprecate, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("deprecate", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_deprecate, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("retire", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_retire, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("retire", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_retire, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("purge", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_purge, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("purge", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_purge, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("compileAccepted", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_compileAccepted, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("compileAccepted", NULL, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_compileAccepted, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
#endif
	ZEND_FE_END
};

#if defined(HAVE_RATCHET_PROTOBUF)
static const zend_function_entry class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_methods[] = {
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, __construct, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, register, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_register, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, registerFiles, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_registerFiles, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, list, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_list, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, get, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_get, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, deprecate, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_deprecate, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, retire, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_retire, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, purge, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_purge, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchemas, compileAccepted, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_compileAccepted, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};
#endif

static const zend_function_entry class_RatchetRelay_Extension_Protobuf_SchemaVersion_methods[] = {
	ZEND_ME(RatchetRelay_Extension_Protobuf_SchemaVersion, __construct, arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_SchemaVersion, version, arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion_version, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_SchemaVersion, state, arginfo_class_RatchetRelay_Extension_Protobuf_SchemaVersion_state, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Extension_Protobuf_ProtobufSchema_methods[] = {
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchema, __construct, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchema, version, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_version, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchema, state, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_state, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchema, rootMessage, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_rootMessage, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_ProtobufSchema, files, arginfo_class_RatchetRelay_Extension_Protobuf_ProtobufSchema_files, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

#if defined(HAVE_RATCHET_PROTOBUF)
static const zend_function_entry class_RatchetRelay_Extension_Protobuf_CompiledSchema_methods[] = {
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, __construct, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema___construct, ZEND_ACC_PRIVATE)
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, compile, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_compile, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, compileFiles, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_compileFiles, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, compileVersions, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_compileVersions, ZEND_ACC_PUBLIC|ZEND_ACC_STATIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, validate, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_validate, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, rootMessage, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_rootMessage, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_CompiledSchema, versions, arginfo_class_RatchetRelay_Extension_Protobuf_CompiledSchema_versions, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};
#endif

static const zend_function_entry class_RatchetRelay_Extension_Protobuf_MessageViolation_methods[] = {
	ZEND_ME(RatchetRelay_Extension_Protobuf_MessageViolation, __construct, arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_MessageViolation, code, arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_code, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_MessageViolation, field, arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_field, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_MessageViolation, path, arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_path, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_MessageViolation, offset, arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_offset, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Extension_Protobuf_MessageViolation, text, arginfo_class_RatchetRelay_Extension_Protobuf_MessageViolation_text, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_RatchetException_methods[] = {
#if (PHP_VERSION_ID >= 80400)
	ZEND_RAW_FENTRY("isRetryable", NULL, arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT, NULL, NULL)
#else
	ZEND_RAW_FENTRY("isRetryable", NULL, arginfo_class_RatchetRelay_Exception_RatchetException_isRetryable, ZEND_ACC_PUBLIC|ZEND_ACC_ABSTRACT)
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
	ZEND_ME(RatchetRelay_Exception_ServerException, errorCode, arginfo_class_RatchetRelay_Exception_ServerException_errorCode, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ServerException, rawCode, arginfo_class_RatchetRelay_Exception_ServerException_rawCode, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_RejectedException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_RejectedException, __construct, arginfo_class_RatchetRelay_Exception_RejectedException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_RejectedException, isRetryable, arginfo_class_RatchetRelay_Exception_RejectedException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_RejectedException, extension, arginfo_class_RatchetRelay_Exception_RejectedException_extension, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_RejectedException, extensionCode, arginfo_class_RatchetRelay_Exception_RejectedException_extensionCode, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_RejectedException, text, arginfo_class_RatchetRelay_Exception_RejectedException_text, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_SubscriptionEndedException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_SubscriptionEndedException, __construct, arginfo_class_RatchetRelay_Exception_SubscriptionEndedException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SubscriptionEndedException, isRetryable, arginfo_class_RatchetRelay_Exception_SubscriptionEndedException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SubscriptionEndedException, errorCode, arginfo_class_RatchetRelay_Exception_SubscriptionEndedException_errorCode, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_StaleVersionException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_StaleVersionException, isRetryable, arginfo_class_RatchetRelay_Exception_StaleVersionException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_CreatedButNotReadException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_CreatedButNotReadException, __construct, arginfo_class_RatchetRelay_Exception_CreatedButNotReadException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_CreatedButNotReadException, isRetryable, arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_CreatedButNotReadException, topicName, arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_topicName, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_CreatedButNotReadException, topicId, arginfo_class_RatchetRelay_Exception_CreatedButNotReadException_topicId, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_ChangePendingException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_ChangePendingException, isRetryable, arginfo_class_RatchetRelay_Exception_ChangePendingException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_FoundingIncompleteException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_FoundingIncompleteException, __construct, arginfo_class_RatchetRelay_Exception_FoundingIncompleteException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_FoundingIncompleteException, isRetryable, arginfo_class_RatchetRelay_Exception_FoundingIncompleteException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_FoundingIncompleteException, committedNodes, arginfo_class_RatchetRelay_Exception_FoundingIncompleteException_committedNodes, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_LeaderTransferFailedException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_LeaderTransferFailedException, __construct, arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_LeaderTransferFailedException, isRetryable, arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_LeaderTransferFailedException, group, arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException_group, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_LeaderTransferFailedException, leader, arginfo_class_RatchetRelay_Exception_LeaderTransferFailedException_leader, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_NodeHoldsMemberListException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_NodeHoldsMemberListException, __construct, arginfo_class_RatchetRelay_Exception_NodeHoldsMemberListException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_NodeHoldsMemberListException, isRetryable, arginfo_class_RatchetRelay_Exception_NodeHoldsMemberListException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_NodeHoldsMemberListException, node, arginfo_class_RatchetRelay_Exception_NodeHoldsMemberListException_node, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_ExtensionCommandException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_ExtensionCommandException, __construct, arginfo_class_RatchetRelay_Exception_ExtensionCommandException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ExtensionCommandException, isRetryable, arginfo_class_RatchetRelay_Exception_ExtensionCommandException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ExtensionCommandException, extension, arginfo_class_RatchetRelay_Exception_ExtensionCommandException_extension, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ExtensionCommandException, op, arginfo_class_RatchetRelay_Exception_ExtensionCommandException_op, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ExtensionCommandException, commandCode, arginfo_class_RatchetRelay_Exception_ExtensionCommandException_commandCode, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_ExtensionCommandException, text, arginfo_class_RatchetRelay_Exception_ExtensionCommandException_text, ZEND_ACC_PUBLIC)
	ZEND_FE_END
};

static const zend_function_entry class_RatchetRelay_Exception_SchemaCompileException_methods[] = {
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, __construct, arginfo_class_RatchetRelay_Exception_SchemaCompileException___construct, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, isRetryable, arginfo_class_RatchetRelay_Exception_SchemaCompileException_isRetryable, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, sourceFile, arginfo_class_RatchetRelay_Exception_SchemaCompileException_sourceFile, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, sourceLine, arginfo_class_RatchetRelay_Exception_SchemaCompileException_sourceLine, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, sourceColumn, arginfo_class_RatchetRelay_Exception_SchemaCompileException_sourceColumn, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, subject, arginfo_class_RatchetRelay_Exception_SchemaCompileException_subject, ZEND_ACC_PUBLIC)
	ZEND_ME(RatchetRelay_Exception_SchemaCompileException, reason, arginfo_class_RatchetRelay_Exception_SchemaCompileException_reason, ZEND_ACC_PUBLIC)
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
	zend_declare_typed_property(class_entry, property_certFile_name, &property_certFile_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_certFile_name, true);

	zval property_keyFile_default_value;
	ZVAL_UNDEF(&property_keyFile_default_value);
	zend_string *property_keyFile_name = zend_string_init("keyFile", sizeof("keyFile") - 1, true);
	zend_declare_typed_property(class_entry, property_keyFile_name, &property_keyFile_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_keyFile_name, true);

	zval property_caFile_default_value;
	ZVAL_UNDEF(&property_caFile_default_value);
	zend_string *property_caFile_name = zend_string_init("caFile", sizeof("caFile") - 1, true);
	zend_declare_typed_property(class_entry, property_caFile_name, &property_caFile_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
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
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_HOST), &property_host_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_port_default_value;
	ZVAL_UNDEF(&property_port_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_PORT), &property_port_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));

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
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_maxFrameBytes_default_value;
	ZVAL_UNDEF(&property_maxFrameBytes_default_value);
	zend_string *property_maxFrameBytes_name = zend_string_init("maxFrameBytes", sizeof("maxFrameBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxFrameBytes_name, &property_maxFrameBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxFrameBytes_name, true);

	zval property_transactionMaxBytes_default_value;
	ZVAL_UNDEF(&property_transactionMaxBytes_default_value);
	zend_string *property_transactionMaxBytes_name = zend_string_init("transactionMaxBytes", sizeof("transactionMaxBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_transactionMaxBytes_name, &property_transactionMaxBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_transactionMaxBytes_name, true);

	zval property_transactionMaxMessages_default_value;
	ZVAL_UNDEF(&property_transactionMaxMessages_default_value);
	zend_string *property_transactionMaxMessages_name = zend_string_init("transactionMaxMessages", sizeof("transactionMaxMessages") - 1, true);
	zend_declare_typed_property(class_entry, property_transactionMaxMessages_name, &property_transactionMaxMessages_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_transactionMaxMessages_name, true);

	zval property_transactionTimeoutMs_default_value;
	ZVAL_UNDEF(&property_transactionTimeoutMs_default_value);
	zend_string *property_transactionTimeoutMs_name = zend_string_init("transactionTimeoutMs", sizeof("transactionTimeoutMs") - 1, true);
	zend_declare_typed_property(class_entry, property_transactionTimeoutMs_name, &property_transactionTimeoutMs_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_transactionTimeoutMs_name, true);

	zval property_maxInFlight_default_value;
	ZVAL_UNDEF(&property_maxInFlight_default_value);
	zend_string *property_maxInFlight_name = zend_string_init("maxInFlight", sizeof("maxInFlight") - 1, true);
	zend_declare_typed_property(class_entry, property_maxInFlight_name, &property_maxInFlight_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxInFlight_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_OutgoingMessage(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "OutgoingMessage", class_RatchetRelay_Messaging_OutgoingMessage_methods);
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
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_id_class_RatchetRelay_Messaging_MessageId, 0, 0));
	zend_string_release_ex(property_id_name, true);

	zval property_value_default_value;
	ZVAL_UNDEF(&property_value_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_VALUE), &property_value_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_headers_default_value;
	ZVAL_UNDEF(&property_headers_default_value);
	zend_string *property_headers_name = zend_string_init("headers", sizeof("headers") - 1, true);
	zend_declare_typed_property(class_entry, property_headers_name, &property_headers_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_headers_name, true);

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

static zend_class_entry *register_class_RatchetRelay_Messaging_Subscription(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "Subscription", class_RatchetRelay_Messaging_Subscription_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_Batch(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "Batch", class_RatchetRelay_Messaging_Batch_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_IncomingMessage(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "IncomingMessage", class_RatchetRelay_Messaging_IncomingMessage_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_SeekPosition(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "SeekPosition", class_RatchetRelay_Messaging_SeekPosition_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_SubscribeOptions(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Messaging", "SubscribeOptions", class_RatchetRelay_Messaging_SubscribeOptions_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_batchMaxMessages_default_value;
	ZVAL_UNDEF(&property_batchMaxMessages_default_value);
	zend_string *property_batchMaxMessages_name = zend_string_init("batchMaxMessages", sizeof("batchMaxMessages") - 1, true);
	zend_declare_typed_property(class_entry, property_batchMaxMessages_name, &property_batchMaxMessages_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_batchMaxMessages_name, true);

	zval property_batchMaxBytes_default_value;
	ZVAL_UNDEF(&property_batchMaxBytes_default_value);
	zend_string *property_batchMaxBytes_name = zend_string_init("batchMaxBytes", sizeof("batchMaxBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_batchMaxBytes_name, &property_batchMaxBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_batchMaxBytes_name, true);

	zval property_start_default_value;
	ZVAL_UNDEF(&property_start_default_value);
	zend_string *property_start_name = zend_string_init("start", sizeof("start") - 1, true);
	zend_string *property_start_class_RatchetRelay_Messaging_StartPosition = zend_string_init("RatchetRelay\\Messaging\\StartPosition", sizeof("RatchetRelay\\Messaging\\StartPosition")-1, 1);
	zend_declare_typed_property(class_entry, property_start_name, &property_start_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_start_class_RatchetRelay_Messaging_StartPosition, 0, 0));
	zend_string_release_ex(property_start_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Messaging_StartPosition(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Messaging\\StartPosition", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Resume", NULL);

	zend_enum_add_case_cstr(class_entry, "Earliest", NULL);

	zend_enum_add_case_cstr(class_entry, "Latest", NULL);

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
	zend_declare_typed_property(class_entry, property_partitions_name, &property_partitions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_partitions_name, true);

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_segmentBytes_default_value;
	ZVAL_UNDEF(&property_segmentBytes_default_value);
	zend_string *property_segmentBytes_name = zend_string_init("segmentBytes", sizeof("segmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_segmentBytes_name, &property_segmentBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_segmentBytes_name, true);

	zval property_retention_default_value;
	ZVAL_UNDEF(&property_retention_default_value);
	zend_string *property_retention_name = zend_string_init("retention", sizeof("retention") - 1, true);
	zend_string *property_retention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_retention_name, &property_retention_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_retention_class_RatchetRelay_Admin_Retention, 0, MAY_BE_NULL));
	zend_string_release_ex(property_retention_name, true);

	zval property_encryption_default_value;
	ZVAL_UNDEF(&property_encryption_default_value);
	zend_string *property_encryption_name = zend_string_init("encryption", sizeof("encryption") - 1, true);
	zend_string *property_encryption_class_RatchetRelay_Admin_Encryption = zend_string_init("RatchetRelay\\Admin\\Encryption", sizeof("RatchetRelay\\Admin\\Encryption")-1, 1);
	zend_declare_typed_property(class_entry, property_encryption_name, &property_encryption_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_encryption_class_RatchetRelay_Admin_Encryption, 0, 0));
	zend_string_release_ex(property_encryption_name, true);

	zval property_group_default_value;
	ZVAL_UNDEF(&property_group_default_value);
	zend_string *property_group_name = zend_string_init("group", sizeof("group") - 1, true);
	zend_declare_typed_property(class_entry, property_group_name, &property_group_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_group_name, true);

	zval property_newGroup_default_value;
	ZVAL_UNDEF(&property_newGroup_default_value);
	zend_string *property_newGroup_name = zend_string_init("newGroup", sizeof("newGroup") - 1, true);
	zend_declare_typed_property(class_entry, property_newGroup_name, &property_newGroup_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_newGroup_name, true);

	zval property_extensions_default_value;
	ZVAL_UNDEF(&property_extensions_default_value);
	zend_string *property_extensions_name = zend_string_init("extensions", sizeof("extensions") - 1, true);
	zend_declare_typed_property(class_entry, property_extensions_name, &property_extensions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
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
	zend_declare_typed_property(class_entry, property_milliseconds_name, &property_milliseconds_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_milliseconds_name, true);

	zval property_forever_default_value;
	ZVAL_UNDEF(&property_forever_default_value);
	zend_string *property_forever_name = zend_string_init("forever", sizeof("forever") - 1, true);
	zend_declare_typed_property(class_entry, property_forever_name, &property_forever_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_forever_name, true);

	zval property_serverDefault_default_value;
	ZVAL_UNDEF(&property_serverDefault_default_value);
	zend_string *property_serverDefault_name = zend_string_init("serverDefault", sizeof("serverDefault") - 1, true);
	zend_declare_typed_property(class_entry, property_serverDefault_name, &property_serverDefault_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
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
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_id_default_value;
	ZVAL_UNDEF(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, true);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_id_name, true);

	zval property_group_default_value;
	ZVAL_UNDEF(&property_group_default_value);
	zend_string *property_group_name = zend_string_init("group", sizeof("group") - 1, true);
	zend_declare_typed_property(class_entry, property_group_name, &property_group_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_group_name, true);

	zval property_partitions_default_value;
	ZVAL_UNDEF(&property_partitions_default_value);
	zend_string *property_partitions_name = zend_string_init("partitions", sizeof("partitions") - 1, true);
	zend_declare_typed_property(class_entry, property_partitions_name, &property_partitions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_partitions_name, true);

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_segmentBytes_default_value;
	ZVAL_UNDEF(&property_segmentBytes_default_value);
	zend_string *property_segmentBytes_name = zend_string_init("segmentBytes", sizeof("segmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_segmentBytes_name, &property_segmentBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_segmentBytes_name, true);

	zval property_retention_default_value;
	ZVAL_UNDEF(&property_retention_default_value);
	zend_string *property_retention_name = zend_string_init("retention", sizeof("retention") - 1, true);
	zend_string *property_retention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_retention_name, &property_retention_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_retention_class_RatchetRelay_Admin_Retention, 0, 0));
	zend_string_release_ex(property_retention_name, true);

	zval property_messageCount_default_value;
	ZVAL_UNDEF(&property_messageCount_default_value);
	zend_string *property_messageCount_name = zend_string_init("messageCount", sizeof("messageCount") - 1, true);
	zend_declare_typed_property(class_entry, property_messageCount_name, &property_messageCount_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_messageCount_name, true);

	zval property_encrypted_default_value;
	ZVAL_UNDEF(&property_encrypted_default_value);
	zend_string *property_encrypted_name = zend_string_init("encrypted", sizeof("encrypted") - 1, true);
	zend_declare_typed_property(class_entry, property_encrypted_name, &property_encrypted_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_encrypted_name, true);

	zval property_settingsVersion_default_value;
	ZVAL_UNDEF(&property_settingsVersion_default_value);
	zend_string *property_settingsVersion_name = zend_string_init("settingsVersion", sizeof("settingsVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_settingsVersion_name, &property_settingsVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_settingsVersion_name, true);

	zval property_extensionVersion_default_value;
	ZVAL_UNDEF(&property_extensionVersion_default_value);
	zend_string *property_extensionVersion_name = zend_string_init("extensionVersion", sizeof("extensionVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_extensionVersion_name, &property_extensionVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_extensionVersion_name, true);

	zval property_extensions_default_value;
	ZVAL_UNDEF(&property_extensions_default_value);
	zend_string *property_extensions_name = zend_string_init("extensions", sizeof("extensions") - 1, true);
	zend_declare_typed_property(class_entry, property_extensions_name, &property_extensions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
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
	zend_declare_typed_property(class_entry, property_topic_name, &property_topic_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topic_name, true);

	zval property_expectedVersion_default_value;
	ZVAL_UNDEF(&property_expectedVersion_default_value);
	zend_string *property_expectedVersion_name = zend_string_init("expectedVersion", sizeof("expectedVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_expectedVersion_name, &property_expectedVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_expectedVersion_name, true);

	zval property_retention_default_value;
	ZVAL_UNDEF(&property_retention_default_value);
	zend_string *property_retention_name = zend_string_init("retention", sizeof("retention") - 1, true);
	zend_string *property_retention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_retention_name, &property_retention_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_retention_class_RatchetRelay_Admin_Retention, 0, MAY_BE_NULL));
	zend_string_release_ex(property_retention_name, true);

	zval property_maxMessageBytes_default_value;
	ZVAL_UNDEF(&property_maxMessageBytes_default_value);
	zend_string *property_maxMessageBytes_name = zend_string_init("maxMessageBytes", sizeof("maxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxMessageBytes_name, &property_maxMessageBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_maxMessageBytes_name, true);

	zval property_segmentBytes_default_value;
	ZVAL_UNDEF(&property_segmentBytes_default_value);
	zend_string *property_segmentBytes_name = zend_string_init("segmentBytes", sizeof("segmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_segmentBytes_name, &property_segmentBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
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
	zend_declare_typed_property(class_entry, property_topic_name, &property_topic_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topic_name, true);

	zval property_expectedVersion_default_value;
	ZVAL_UNDEF(&property_expectedVersion_default_value);
	zend_string *property_expectedVersion_name = zend_string_init("expectedVersion", sizeof("expectedVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_expectedVersion_name, &property_expectedVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_expectedVersion_name, true);

	zval property_enable_default_value;
	ZVAL_UNDEF(&property_enable_default_value);
	zend_string *property_enable_name = zend_string_init("enable", sizeof("enable") - 1, true);
	zend_declare_typed_property(class_entry, property_enable_name, &property_enable_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_enable_name, true);

	zval property_disable_default_value;
	ZVAL_UNDEF(&property_disable_default_value);
	zend_string *property_disable_name = zend_string_init("disable", sizeof("disable") - 1, true);
	zend_declare_typed_property(class_entry, property_disable_name, &property_disable_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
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

static zend_class_entry *register_class_RatchetRelay_Admin_UpdateImpact(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "UpdateImpact", class_RatchetRelay_Admin_UpdateImpact_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	zval property_settingsVersion_default_value;
	ZVAL_UNDEF(&property_settingsVersion_default_value);
	zend_string *property_settingsVersion_name = zend_string_init("settingsVersion", sizeof("settingsVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_settingsVersion_name, &property_settingsVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_settingsVersion_name, true);

	zval property_changed_default_value;
	ZVAL_UNDEF(&property_changed_default_value);
	zend_string *property_changed_name = zend_string_init("changed", sizeof("changed") - 1, true);
	zend_declare_typed_property(class_entry, property_changed_name, &property_changed_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_changed_name, true);

	zval property_reductions_default_value;
	ZVAL_UNDEF(&property_reductions_default_value);
	zend_string *property_reductions_name = zend_string_init("reductions", sizeof("reductions") - 1, true);
	zend_declare_typed_property(class_entry, property_reductions_name, &property_reductions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_reductions_name, true);

	zval property_oldRetention_default_value;
	ZVAL_UNDEF(&property_oldRetention_default_value);
	zend_string *property_oldRetention_name = zend_string_init("oldRetention", sizeof("oldRetention") - 1, true);
	zend_string *property_oldRetention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_oldRetention_name, &property_oldRetention_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_oldRetention_class_RatchetRelay_Admin_Retention, 0, 0));
	zend_string_release_ex(property_oldRetention_name, true);

	zval property_newRetention_default_value;
	ZVAL_UNDEF(&property_newRetention_default_value);
	zend_string *property_newRetention_name = zend_string_init("newRetention", sizeof("newRetention") - 1, true);
	zend_string *property_newRetention_class_RatchetRelay_Admin_Retention = zend_string_init("RatchetRelay\\Admin\\Retention", sizeof("RatchetRelay\\Admin\\Retention")-1, 1);
	zend_declare_typed_property(class_entry, property_newRetention_name, &property_newRetention_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_newRetention_class_RatchetRelay_Admin_Retention, 0, 0));
	zend_string_release_ex(property_newRetention_name, true);

	zval property_oldMaxMessageBytes_default_value;
	ZVAL_UNDEF(&property_oldMaxMessageBytes_default_value);
	zend_string *property_oldMaxMessageBytes_name = zend_string_init("oldMaxMessageBytes", sizeof("oldMaxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_oldMaxMessageBytes_name, &property_oldMaxMessageBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldMaxMessageBytes_name, true);

	zval property_newMaxMessageBytes_default_value;
	ZVAL_UNDEF(&property_newMaxMessageBytes_default_value);
	zend_string *property_newMaxMessageBytes_name = zend_string_init("newMaxMessageBytes", sizeof("newMaxMessageBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_newMaxMessageBytes_name, &property_newMaxMessageBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_newMaxMessageBytes_name, true);

	zval property_oldSegmentBytes_default_value;
	ZVAL_UNDEF(&property_oldSegmentBytes_default_value);
	zend_string *property_oldSegmentBytes_name = zend_string_init("oldSegmentBytes", sizeof("oldSegmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_oldSegmentBytes_name, &property_oldSegmentBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_oldSegmentBytes_name, true);

	zval property_newSegmentBytes_default_value;
	ZVAL_UNDEF(&property_newSegmentBytes_default_value);
	zend_string *property_newSegmentBytes_name = zend_string_init("newSegmentBytes", sizeof("newSegmentBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_newSegmentBytes_name, &property_newSegmentBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_newSegmentBytes_name, true);

	zval property_removedFiles_default_value;
	ZVAL_UNDEF(&property_removedFiles_default_value);
	zend_string *property_removedFiles_name = zend_string_init("removedFiles", sizeof("removedFiles") - 1, true);
	zend_declare_typed_property(class_entry, property_removedFiles_name, &property_removedFiles_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removedFiles_name, true);

	zval property_removedBytes_default_value;
	ZVAL_UNDEF(&property_removedBytes_default_value);
	zend_string *property_removedBytes_name = zend_string_init("removedBytes", sizeof("removedBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_removedBytes_name, &property_removedBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removedBytes_name, true);

	zval property_removedMessages_default_value;
	ZVAL_UNDEF(&property_removedMessages_default_value);
	zend_string *property_removedMessages_name = zend_string_init("removedMessages", sizeof("removedMessages") - 1, true);
	zend_declare_typed_property(class_entry, property_removedMessages_name, &property_removedMessages_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removedMessages_name, true);

	zval property_measured_default_value;
	ZVAL_UNDEF(&property_measured_default_value);
	zend_string *property_measured_name = zend_string_init("measured", sizeof("measured") - 1, true);
	zend_declare_typed_property(class_entry, property_measured_name, &property_measured_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_measured_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Admin_DeleteImpact(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Admin", "DeleteImpact", class_RatchetRelay_Admin_DeleteImpact_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	zval property_partitions_default_value;
	ZVAL_UNDEF(&property_partitions_default_value);
	zend_string *property_partitions_name = zend_string_init("partitions", sizeof("partitions") - 1, true);
	zend_declare_typed_property(class_entry, property_partitions_name, &property_partitions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_partitions_name, true);

	zval property_messageCount_default_value;
	ZVAL_UNDEF(&property_messageCount_default_value);
	zend_string *property_messageCount_name = zend_string_init("messageCount", sizeof("messageCount") - 1, true);
	zend_declare_typed_property(class_entry, property_messageCount_name, &property_messageCount_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_messageCount_name, true);

	zval property_bytes_default_value;
	ZVAL_UNDEF(&property_bytes_default_value);
	zend_string *property_bytes_name = zend_string_init("bytes", sizeof("bytes") - 1, true);
	zend_declare_typed_property(class_entry, property_bytes_name, &property_bytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_bytes_name, true);

	zval property_aclRules_default_value;
	ZVAL_UNDEF(&property_aclRules_default_value);
	zend_string *property_aclRules_name = zend_string_init("aclRules", sizeof("aclRules") - 1, true);
	zend_declare_typed_property(class_entry, property_aclRules_name, &property_aclRules_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_aclRules_name, true);

	zval property_activeConsumers_default_value;
	ZVAL_UNDEF(&property_activeConsumers_default_value);
	zend_string *property_activeConsumers_name = zend_string_init("activeConsumers", sizeof("activeConsumers") - 1, true);
	zend_declare_typed_property(class_entry, property_activeConsumers_name, &property_activeConsumers_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_activeConsumers_name, true);

	zval property_cursors_default_value;
	ZVAL_UNDEF(&property_cursors_default_value);
	zend_string *property_cursors_name = zend_string_init("cursors", sizeof("cursors") - 1, true);
	zend_declare_typed_property(class_entry, property_cursors_name, &property_cursors_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_cursors_name, true);

	zval property_stagedTransactions_default_value;
	ZVAL_UNDEF(&property_stagedTransactions_default_value);
	zend_string *property_stagedTransactions_name = zend_string_init("stagedTransactions", sizeof("stagedTransactions") - 1, true);
	zend_declare_typed_property(class_entry, property_stagedTransactions_name, &property_stagedTransactions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_stagedTransactions_name, true);

	zval property_preparedTransactions_default_value;
	ZVAL_UNDEF(&property_preparedTransactions_default_value);
	zend_string *property_preparedTransactions_name = zend_string_init("preparedTransactions", sizeof("preparedTransactions") - 1, true);
	zend_declare_typed_property(class_entry, property_preparedTransactions_name, &property_preparedTransactions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_preparedTransactions_name, true);

	zval property_deletedGroup_default_value;
	ZVAL_UNDEF(&property_deletedGroup_default_value);
	zend_string *property_deletedGroup_name = zend_string_init("deletedGroup", sizeof("deletedGroup") - 1, true);
	zend_declare_typed_property(class_entry, property_deletedGroup_name, &property_deletedGroup_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_deletedGroup_name, true);

	zval property_deletedGroupBytes_default_value;
	ZVAL_UNDEF(&property_deletedGroupBytes_default_value);
	zend_string *property_deletedGroupBytes_name = zend_string_init("deletedGroupBytes", sizeof("deletedGroupBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_deletedGroupBytes_name, &property_deletedGroupBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_deletedGroupBytes_name, true);

	zval property_measured_default_value;
	ZVAL_UNDEF(&property_measured_default_value);
	zend_string *property_measured_name = zend_string_init("measured", sizeof("measured") - 1, true);
	zend_declare_typed_property(class_entry, property_measured_name, &property_measured_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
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
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	zval property_extensionVersion_default_value;
	ZVAL_UNDEF(&property_extensionVersion_default_value);
	zend_string *property_extensionVersion_name = zend_string_init("extensionVersion", sizeof("extensionVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_extensionVersion_name, &property_extensionVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_extensionVersion_name, true);

	zval property_added_default_value;
	ZVAL_UNDEF(&property_added_default_value);
	zend_string *property_added_name = zend_string_init("added", sizeof("added") - 1, true);
	zend_declare_typed_property(class_entry, property_added_name, &property_added_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_added_name, true);

	zval property_removed_default_value;
	ZVAL_UNDEF(&property_removed_default_value);
	zend_string *property_removed_name = zend_string_init("removed", sizeof("removed") - 1, true);
	zend_declare_typed_property(class_entry, property_removed_name, &property_removed_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_removed_name, true);

	zval property_enabledCount_default_value;
	ZVAL_UNDEF(&property_enabledCount_default_value);
	zend_string *property_enabledCount_name = zend_string_init("enabledCount", sizeof("enabledCount") - 1, true);
	zend_declare_typed_property(class_entry, property_enabledCount_name, &property_enabledCount_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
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
	zend_declare_typed_property(class_entry, property_sequence_name, &property_sequence_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_sequence_name, true);

	zval property_commitTime_default_value;
	ZVAL_UNDEF(&property_commitTime_default_value);
	zend_string *property_commitTime_name = zend_string_init("commitTime", sizeof("commitTime") - 1, true);
	zend_string *property_commitTime_class_DateTimeImmutable = zend_string_init("DateTimeImmutable", sizeof("DateTimeImmutable")-1, 1);
	zend_declare_typed_property(class_entry, property_commitTime_name, &property_commitTime_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_commitTime_class_DateTimeImmutable, 0, 0));
	zend_string_release_ex(property_commitTime_name, true);

	zval property_messageId_default_value;
	ZVAL_UNDEF(&property_messageId_default_value);
	zend_string *property_messageId_name = zend_string_init("messageId", sizeof("messageId") - 1, true);
	zend_string *property_messageId_class_RatchetRelay_Messaging_MessageId = zend_string_init("RatchetRelay\\Messaging\\MessageId", sizeof("RatchetRelay\\Messaging\\MessageId")-1, 1);
	zend_declare_typed_property(class_entry, property_messageId_name, &property_messageId_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_messageId_class_RatchetRelay_Messaging_MessageId, 0, 0));
	zend_string_release_ex(property_messageId_name, true);

	zval property_value_default_value;
	ZVAL_UNDEF(&property_value_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_VALUE), &property_value_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));

	zval property_valueSize_default_value;
	ZVAL_UNDEF(&property_valueSize_default_value);
	zend_string *property_valueSize_name = zend_string_init("valueSize", sizeof("valueSize") - 1, true);
	zend_declare_typed_property(class_entry, property_valueSize_name, &property_valueSize_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_valueSize_name, true);

	zval property_schemaVersion_default_value;
	ZVAL_UNDEF(&property_schemaVersion_default_value);
	zend_string *property_schemaVersion_name = zend_string_init("schemaVersion", sizeof("schemaVersion") - 1, true);
	zend_declare_typed_property(class_entry, property_schemaVersion_name, &property_schemaVersion_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_schemaVersion_name, true);

	zval property_headers_default_value;
	ZVAL_UNDEF(&property_headers_default_value);
	zend_string *property_headers_name = zend_string_init("headers", sizeof("headers") - 1, true);
	zend_declare_typed_property(class_entry, property_headers_name, &property_headers_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_headers_name, true);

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
	zend_declare_typed_property(class_entry, property_version_name, &property_version_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_version_name, true);

	zval property_rules_default_value;
	ZVAL_UNDEF(&property_rules_default_value);
	zend_string *property_rules_name = zend_string_init("rules", sizeof("rules") - 1, true);
	zend_declare_typed_property(class_entry, property_rules_name, &property_rules_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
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
	zend_declare_typed_property(class_entry, property_principalPattern_name, &property_principalPattern_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_principalPattern_name, true);

	zval property_topicPattern_default_value;
	ZVAL_UNDEF(&property_topicPattern_default_value);
	zend_string *property_topicPattern_name = zend_string_init("topicPattern", sizeof("topicPattern") - 1, true);
	zend_declare_typed_property(class_entry, property_topicPattern_name, &property_topicPattern_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topicPattern_name, true);

	zval property_actions_default_value;
	ZVAL_UNDEF(&property_actions_default_value);
	zend_string *property_actions_name = zend_string_init("actions", sizeof("actions") - 1, true);
	zend_declare_typed_property(class_entry, property_actions_name, &property_actions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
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
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_CODE), &property_code_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));

	zval property_text_default_value;
	ZVAL_UNDEF(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, true);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_text_name, true);

	zval property_body_default_value;
	ZVAL_UNDEF(&property_body_default_value);
	zend_string *property_body_name = zend_string_init("body", sizeof("body") - 1, true);
	zend_declare_typed_property(class_entry, property_body_name, &property_body_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_body_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_ClusterInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "ClusterInterface", class_RatchetRelay_Cluster_ClusterInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_Cluster(zend_class_entry *class_entry_RatchetRelay_Cluster_ClusterInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "Cluster", class_RatchetRelay_Cluster_Cluster_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Cluster_ClusterInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_NodesInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "NodesInterface", class_RatchetRelay_Cluster_NodesInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_Nodes(zend_class_entry *class_entry_RatchetRelay_Cluster_NodesInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "Nodes", class_RatchetRelay_Cluster_Nodes_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Cluster_NodesInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_WaitFor(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Cluster\\WaitFor", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Member", NULL);

	zend_enum_add_case_cstr(class_entry, "Voter", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_NodeInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "NodeInfo", class_RatchetRelay_Cluster_NodeInfo_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_id_default_value;
	ZVAL_UNDEF(&property_id_default_value);
	zend_string *property_id_name = zend_string_init("id", sizeof("id") - 1, true);
	zend_declare_typed_property(class_entry, property_id_name, &property_id_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_id_name, true);

	zval property_address_default_value;
	ZVAL_UNDEF(&property_address_default_value);
	zend_string *property_address_name = zend_string_init("address", sizeof("address") - 1, true);
	zend_string *property_address_class_RatchetRelay_NodeAddress = zend_string_init("RatchetRelay\\\116odeAddress", sizeof("RatchetRelay\\\116odeAddress")-1, 1);
	zend_declare_typed_property(class_entry, property_address_name, &property_address_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_address_class_RatchetRelay_NodeAddress, 0, 0));
	zend_string_release_ex(property_address_name, true);

	zval property_voting_default_value;
	ZVAL_UNDEF(&property_voting_default_value);
	zend_string *property_voting_name = zend_string_init("voting", sizeof("voting") - 1, true);
	zend_declare_typed_property(class_entry, property_voting_name, &property_voting_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_voting_name, true);

	zval property_readOnly_default_value;
	ZVAL_UNDEF(&property_readOnly_default_value);
	zend_string *property_readOnly_name = zend_string_init("readOnly", sizeof("readOnly") - 1, true);
	zend_declare_typed_property(class_entry, property_readOnly_name, &property_readOnly_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_readOnly_name, true);

	zval property_answeringNode_default_value;
	ZVAL_UNDEF(&property_answeringNode_default_value);
	zend_string *property_answeringNode_name = zend_string_init("answeringNode", sizeof("answeringNode") - 1, true);
	zend_declare_typed_property(class_entry, property_answeringNode_name, &property_answeringNode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_answeringNode_name, true);

	zval property_health_default_value;
	ZVAL_UNDEF(&property_health_default_value);
	zend_string *property_health_name = zend_string_init("health", sizeof("health") - 1, true);
	zend_string *property_health_class_RatchetRelay_Cluster_NodeHealth = zend_string_init("RatchetRelay\\Cluster\\\116odeHealth", sizeof("RatchetRelay\\Cluster\\\116odeHealth")-1, 1);
	zend_declare_typed_property(class_entry, property_health_name, &property_health_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_health_class_RatchetRelay_Cluster_NodeHealth, 0, 0));
	zend_string_release_ex(property_health_name, true);

	zval property_healthReportAgeMs_default_value;
	ZVAL_UNDEF(&property_healthReportAgeMs_default_value);
	zend_string *property_healthReportAgeMs_name = zend_string_init("healthReportAgeMs", sizeof("healthReportAgeMs") - 1, true);
	zend_declare_typed_property(class_entry, property_healthReportAgeMs_name, &property_healthReportAgeMs_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG|MAY_BE_NULL));
	zend_string_release_ex(property_healthReportAgeMs_name, true);

	zval property_groupNotOpen_default_value;
	ZVAL_UNDEF(&property_groupNotOpen_default_value);
	zend_string *property_groupNotOpen_name = zend_string_init("groupNotOpen", sizeof("groupNotOpen") - 1, true);
	zend_declare_typed_property(class_entry, property_groupNotOpen_name, &property_groupNotOpen_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_groupNotOpen_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_NodeHealth(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "NodeHealth", class_RatchetRelay_Cluster_NodeHealth_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_state_default_value;
	ZVAL_UNDEF(&property_state_default_value);
	zend_string *property_state_name = zend_string_init("state", sizeof("state") - 1, true);
	zend_string *property_state_class_RatchetRelay_Cluster_HealthState = zend_string_init("RatchetRelay\\Cluster\\HealthState", sizeof("RatchetRelay\\Cluster\\HealthState")-1, 1);
	zend_declare_typed_property(class_entry, property_state_name, &property_state_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_state_class_RatchetRelay_Cluster_HealthState, 0, 0));
	zend_string_release_ex(property_state_name, true);

	zval property_reasons_default_value;
	ZVAL_UNDEF(&property_reasons_default_value);
	zend_string *property_reasons_name = zend_string_init("reasons", sizeof("reasons") - 1, true);
	zend_declare_typed_property(class_entry, property_reasons_name, &property_reasons_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_reasons_name, true);

	zval property_unknownReasonBits_default_value;
	ZVAL_UNDEF(&property_unknownReasonBits_default_value);
	zend_string *property_unknownReasonBits_name = zend_string_init("unknownReasonBits", sizeof("unknownReasonBits") - 1, true);
	zend_declare_typed_property(class_entry, property_unknownReasonBits_name, &property_unknownReasonBits_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_unknownReasonBits_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_HealthState(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Cluster\\HealthState", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Ok", NULL);

	zend_enum_add_case_cstr(class_entry, "Degraded", NULL);

	zend_enum_add_case_cstr(class_entry, "Unhealthy", NULL);

	zend_enum_add_case_cstr(class_entry, "Unknown", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_HealthReason(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Cluster\\HealthReason", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "ExtensionMissing", NULL);

	zend_enum_add_case_cstr(class_entry, "ApplyStopped", NULL);

	zend_enum_add_case_cstr(class_entry, "GroupNotOpen", NULL);

	zend_enum_add_case_cstr(class_entry, "ClusterHeldOut", NULL);

	zend_enum_add_case_cstr(class_entry, "LogFull", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_ClusterHealth(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "ClusterHealth", class_RatchetRelay_Cluster_ClusterHealth_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_worstState_default_value;
	ZVAL_UNDEF(&property_worstState_default_value);
	zend_string *property_worstState_name = zend_string_init("worstState", sizeof("worstState") - 1, true);
	zend_string *property_worstState_class_RatchetRelay_Cluster_HealthState = zend_string_init("RatchetRelay\\Cluster\\HealthState", sizeof("RatchetRelay\\Cluster\\HealthState")-1, 1);
	zend_declare_typed_property(class_entry, property_worstState_name, &property_worstState_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_worstState_class_RatchetRelay_Cluster_HealthState, 0, 0));
	zend_string_release_ex(property_worstState_name, true);

	zval property_nodes_default_value;
	ZVAL_UNDEF(&property_nodes_default_value);
	zend_string *property_nodes_name = zend_string_init("nodes", sizeof("nodes") - 1, true);
	zend_declare_typed_property(class_entry, property_nodes_name, &property_nodes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_nodes_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_DataGroupsInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "DataGroupsInterface", class_RatchetRelay_Cluster_DataGroupsInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_DataGroups(zend_class_entry *class_entry_RatchetRelay_Cluster_DataGroupsInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "DataGroups", class_RatchetRelay_Cluster_DataGroups_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Cluster_DataGroupsInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_DataGroupInfo(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "DataGroupInfo", class_RatchetRelay_Cluster_DataGroupInfo_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_name_default_value;
	ZVAL_UNDEF(&property_name_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_NAME), &property_name_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));

	zval property_leader_default_value;
	ZVAL_UNDEF(&property_leader_default_value);
	zend_string *property_leader_name = zend_string_init("leader", sizeof("leader") - 1, true);
	zend_string *property_leader_class_RatchetRelay_Cluster_NodeInfo = zend_string_init("RatchetRelay\\Cluster\\\116odeInfo", sizeof("RatchetRelay\\Cluster\\\116odeInfo")-1, 1);
	zend_declare_typed_property(class_entry, property_leader_name, &property_leader_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_leader_class_RatchetRelay_Cluster_NodeInfo, 0, MAY_BE_NULL));
	zend_string_release_ex(property_leader_name, true);

	zval property_members_default_value;
	ZVAL_UNDEF(&property_members_default_value);
	zend_string *property_members_name = zend_string_init("members", sizeof("members") - 1, true);
	zend_declare_typed_property(class_entry, property_members_name, &property_members_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_members_name, true);

	zval property_voters_default_value;
	ZVAL_UNDEF(&property_voters_default_value);
	zend_string *property_voters_name = zend_string_init("voters", sizeof("voters") - 1, true);
	zend_declare_typed_property(class_entry, property_voters_name, &property_voters_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_voters_name, true);

	zval property_learners_default_value;
	ZVAL_UNDEF(&property_learners_default_value);
	zend_string *property_learners_name = zend_string_init("learners", sizeof("learners") - 1, true);
	zend_declare_typed_property(class_entry, property_learners_name, &property_learners_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_learners_name, true);

	zval property_topicCount_default_value;
	ZVAL_UNDEF(&property_topicCount_default_value);
	zend_string *property_topicCount_name = zend_string_init("topicCount", sizeof("topicCount") - 1, true);
	zend_declare_typed_property(class_entry, property_topicCount_name, &property_topicCount_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicCount_name, true);

	zval property_txlogBytes_default_value;
	ZVAL_UNDEF(&property_txlogBytes_default_value);
	zend_string *property_txlogBytes_name = zend_string_init("txlogBytes", sizeof("txlogBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_txlogBytes_name, &property_txlogBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_txlogBytes_name, true);

	zval property_zoneFilter_default_value;
	ZVAL_UNDEF(&property_zoneFilter_default_value);
	zend_string *property_zoneFilter_name = zend_string_init("zoneFilter", sizeof("zoneFilter") - 1, true);
	zend_declare_typed_property(class_entry, property_zoneFilter_name, &property_zoneFilter_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_zoneFilter_name, true);

	zval property_tagFilters_default_value;
	ZVAL_UNDEF(&property_tagFilters_default_value);
	zend_string *property_tagFilters_name = zend_string_init("tagFilters", sizeof("tagFilters") - 1, true);
	zend_declare_typed_property(class_entry, property_tagFilters_name, &property_tagFilters_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_tagFilters_name, true);

	zval property_clusterGroup_default_value;
	ZVAL_UNDEF(&property_clusterGroup_default_value);
	zend_string *property_clusterGroup_name = zend_string_init("clusterGroup", sizeof("clusterGroup") - 1, true);
	zend_declare_typed_property(class_entry, property_clusterGroup_name, &property_clusterGroup_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_clusterGroup_name, true);

	zval property_defaultGroup_default_value;
	ZVAL_UNDEF(&property_defaultGroup_default_value);
	zend_string *property_defaultGroup_name = zend_string_init("defaultGroup", sizeof("defaultGroup") - 1, true);
	zend_declare_typed_property(class_entry, property_defaultGroup_name, &property_defaultGroup_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_defaultGroup_name, true);

	zval property_degraded_default_value;
	ZVAL_UNDEF(&property_degraded_default_value);
	zend_string *property_degraded_name = zend_string_init("degraded", sizeof("degraded") - 1, true);
	zend_declare_typed_property(class_entry, property_degraded_name, &property_degraded_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_degraded_name, true);

	zval property_hostedByAnsweringNode_default_value;
	ZVAL_UNDEF(&property_hostedByAnsweringNode_default_value);
	zend_string *property_hostedByAnsweringNode_name = zend_string_init("hostedByAnsweringNode", sizeof("hostedByAnsweringNode") - 1, true);
	zend_declare_typed_property(class_entry, property_hostedByAnsweringNode_name, &property_hostedByAnsweringNode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_hostedByAnsweringNode_name, true);

	zval property_leaderTransferRunning_default_value;
	ZVAL_UNDEF(&property_leaderTransferRunning_default_value);
	zend_string *property_leaderTransferRunning_name = zend_string_init("leaderTransferRunning", sizeof("leaderTransferRunning") - 1, true);
	zend_declare_typed_property(class_entry, property_leaderTransferRunning_name, &property_leaderTransferRunning_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_leaderTransferRunning_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_SettingsInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "SettingsInterface", class_RatchetRelay_Cluster_SettingsInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_Settings(zend_class_entry *class_entry_RatchetRelay_Cluster_SettingsInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "Settings", class_RatchetRelay_Cluster_Settings_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Cluster_SettingsInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_SettingResult(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "SettingResult", class_RatchetRelay_Cluster_SettingResult_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_restartRequired_default_value;
	ZVAL_UNDEF(&property_restartRequired_default_value);
	zend_string *property_restartRequired_name = zend_string_init("restartRequired", sizeof("restartRequired") - 1, true);
	zend_declare_typed_property(class_entry, property_restartRequired_name, &property_restartRequired_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_BOOL));
	zend_string_release_ex(property_restartRequired_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_ClusterSettings(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "ClusterSettings", class_RatchetRelay_Cluster_ClusterSettings_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_maxFrameBytes_default_value;
	ZVAL_UNDEF(&property_maxFrameBytes_default_value);
	zend_string *property_maxFrameBytes_name = zend_string_init("maxFrameBytes", sizeof("maxFrameBytes") - 1, true);
	zend_declare_typed_property(class_entry, property_maxFrameBytes_name, &property_maxFrameBytes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxFrameBytes_name, true);

	zval property_maxInflightAppends_default_value;
	ZVAL_UNDEF(&property_maxInflightAppends_default_value);
	zend_string *property_maxInflightAppends_name = zend_string_init("maxInflightAppends", sizeof("maxInflightAppends") - 1, true);
	zend_declare_typed_property(class_entry, property_maxInflightAppends_name, &property_maxInflightAppends_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxInflightAppends_name, true);

	zval property_minVoters_default_value;
	ZVAL_UNDEF(&property_minVoters_default_value);
	zend_string *property_minVoters_name = zend_string_init("minVoters", sizeof("minVoters") - 1, true);
	zend_declare_typed_property(class_entry, property_minVoters_name, &property_minVoters_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_minVoters_name, true);

	zval property_maxGroups_default_value;
	ZVAL_UNDEF(&property_maxGroups_default_value);
	zend_string *property_maxGroups_name = zend_string_init("maxGroups", sizeof("maxGroups") - 1, true);
	zend_declare_typed_property(class_entry, property_maxGroups_name, &property_maxGroups_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_maxGroups_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Cluster_ClusterFounder(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Cluster", "ClusterFounder", class_RatchetRelay_Cluster_ClusterFounder_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	zval property_nodes_default_value;
	ZVAL_UNDEF(&property_nodes_default_value);
	zend_string *property_nodes_name = zend_string_init("nodes", sizeof("nodes") - 1, true);
	zend_declare_typed_property(class_entry, property_nodes_name, &property_nodes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_nodes_name, true);

	zval property_tls_default_value;
	ZVAL_UNDEF(&property_tls_default_value);
	zend_string *property_tls_name = zend_string_init("tls", sizeof("tls") - 1, true);
	zend_string *property_tls_class_RatchetRelay_TlsConfig = zend_string_init("RatchetRelay\\TlsConfig", sizeof("RatchetRelay\\TlsConfig")-1, 1);
	zend_declare_typed_property(class_entry, property_tls_name, &property_tls_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_tls_class_RatchetRelay_TlsConfig, 0, 0));
	zend_string_release_ex(property_tls_name, true);

	zval property_serverIdentity_default_value;
	ZVAL_UNDEF(&property_serverIdentity_default_value);
	zend_string *property_serverIdentity_name = zend_string_init("serverIdentity", sizeof("serverIdentity") - 1, true);
	zend_declare_typed_property(class_entry, property_serverIdentity_name, &property_serverIdentity_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_serverIdentity_name, true);

	zval property_voters_default_value;
	ZVAL_UNDEF(&property_voters_default_value);
	zend_string *property_voters_name = zend_string_init("voters", sizeof("voters") - 1, true);
	zend_declare_typed_property(class_entry, property_voters_name, &property_voters_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_voters_name, true);

	zval property_settings_default_value;
	ZVAL_UNDEF(&property_settings_default_value);
	zend_string *property_settings_name = zend_string_init("settings", sizeof("settings") - 1, true);
	zend_string *property_settings_class_RatchetRelay_Cluster_ClusterSettings = zend_string_init("RatchetRelay\\Cluster\\ClusterSettings", sizeof("RatchetRelay\\Cluster\\ClusterSettings")-1, 1);
	zend_declare_typed_property(class_entry, property_settings_name, &property_settings_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_settings_class_RatchetRelay_Cluster_ClusterSettings, 0, 0));
	zend_string_release_ex(property_settings_name, true);

	zval property_timeoutMs_default_value;
	ZVAL_UNDEF(&property_timeoutMs_default_value);
	zend_string *property_timeoutMs_name = zend_string_init("timeoutMs", sizeof("timeoutMs") - 1, true);
	zend_declare_typed_property(class_entry, property_timeoutMs_name, &property_timeoutMs_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_timeoutMs_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Extension\\Protobuf", "ProtobufSchemasInterface", class_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface_methods);
	class_entry = zend_register_internal_interface(&ce);

	zval const_CODE_BAD_REQUEST_value;
	ZVAL_LONG(&const_CODE_BAD_REQUEST_value, 1);
	zend_string *const_CODE_BAD_REQUEST_name = zend_string_init_interned("CODE_BAD_REQUEST", sizeof("CODE_BAD_REQUEST") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_BAD_REQUEST_name, &const_CODE_BAD_REQUEST_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_BAD_REQUEST_name, &const_CODE_BAD_REQUEST_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_BAD_REQUEST_name, true);

	zval const_CODE_NO_VERSION_value;
	ZVAL_LONG(&const_CODE_NO_VERSION_value, 2);
	zend_string *const_CODE_NO_VERSION_name = zend_string_init_interned("CODE_NO_VERSION", sizeof("CODE_NO_VERSION") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_NO_VERSION_name, &const_CODE_NO_VERSION_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_NO_VERSION_name, &const_CODE_NO_VERSION_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_NO_VERSION_name, true);

	zval const_CODE_REFUSED_value;
	ZVAL_LONG(&const_CODE_REFUSED_value, 3);
	zend_string *const_CODE_REFUSED_name = zend_string_init_interned("CODE_REFUSED", sizeof("CODE_REFUSED") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_REFUSED_name, &const_CODE_REFUSED_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_REFUSED_name, &const_CODE_REFUSED_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_REFUSED_name, true);

	zval const_CODE_CONFLICT_value;
	ZVAL_LONG(&const_CODE_CONFLICT_value, 4);
	zend_string *const_CODE_CONFLICT_name = zend_string_init_interned("CODE_CONFLICT", sizeof("CODE_CONFLICT") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_CONFLICT_name, &const_CODE_CONFLICT_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_CONFLICT_name, &const_CODE_CONFLICT_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_CONFLICT_name, true);

	zval const_CODE_LIMIT_value;
	ZVAL_LONG(&const_CODE_LIMIT_value, 5);
	zend_string *const_CODE_LIMIT_name = zend_string_init_interned("CODE_LIMIT", sizeof("CODE_LIMIT") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_LIMIT_name, &const_CODE_LIMIT_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_LIMIT_name, &const_CODE_LIMIT_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_LIMIT_name, true);

	zval const_CODE_INTERNAL_value;
	ZVAL_LONG(&const_CODE_INTERNAL_value, 6);
	zend_string *const_CODE_INTERNAL_name = zend_string_init_interned("CODE_INTERNAL", sizeof("CODE_INTERNAL") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_INTERNAL_name, &const_CODE_INTERNAL_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_INTERNAL_name, &const_CODE_INTERNAL_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_INTERNAL_name, true);

	zval const_CODE_NOT_LEADER_value;
	ZVAL_LONG(&const_CODE_NOT_LEADER_value, 7);
	zend_string *const_CODE_NOT_LEADER_name = zend_string_init_interned("CODE_NOT_LEADER", sizeof("CODE_NOT_LEADER") - 1, true);
#if (PHP_VERSION_ID >= 80300)
	zend_declare_typed_class_constant(class_entry, const_CODE_NOT_LEADER_name, &const_CODE_NOT_LEADER_value, ZEND_ACC_PUBLIC, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
#else
	zend_declare_class_constant_ex(class_entry, const_CODE_NOT_LEADER_name, &const_CODE_NOT_LEADER_value, ZEND_ACC_PUBLIC, NULL);
#endif
	zend_string_release_ex(const_CODE_NOT_LEADER_name, true);

	return class_entry;
}

#if defined(HAVE_RATCHET_PROTOBUF)
static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_ProtobufSchemas(zend_class_entry *class_entry_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Extension\\Protobuf", "ProtobufSchemas", class_RatchetRelay_Extension_Protobuf_ProtobufSchemas_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif
	zend_class_implements(class_entry, 1, class_entry_RatchetRelay_Extension_Protobuf_ProtobufSchemasInterface);

	zval property_client_default_value;
	ZVAL_UNDEF(&property_client_default_value);
	zend_string *property_client_name = zend_string_init("client", sizeof("client") - 1, true);
	zend_string *property_client_class_RatchetRelay_Client = zend_string_init("RatchetRelay\\Client", sizeof("RatchetRelay\\Client")-1, 1);
	zend_declare_typed_property(class_entry, property_client_name, &property_client_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_client_class_RatchetRelay_Client, 0, 0));
	zend_string_release_ex(property_client_name, true);

	return class_entry;
}
#endif

static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_SchemaState(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Extension\\Protobuf\\SchemaState", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Active", NULL);

	zend_enum_add_case_cstr(class_entry, "Deprecated", NULL);

	zend_enum_add_case_cstr(class_entry, "Retired", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_SchemaVersion(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Extension\\Protobuf", "SchemaVersion", class_RatchetRelay_Extension_Protobuf_SchemaVersion_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_version_default_value;
	ZVAL_UNDEF(&property_version_default_value);
	zend_string *property_version_name = zend_string_init("version", sizeof("version") - 1, true);
	zend_declare_typed_property(class_entry, property_version_name, &property_version_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_version_name, true);

	zval property_state_default_value;
	ZVAL_UNDEF(&property_state_default_value);
	zend_string *property_state_name = zend_string_init("state", sizeof("state") - 1, true);
	zend_string *property_state_class_RatchetRelay_Extension_Protobuf_SchemaState = zend_string_init("RatchetRelay\\Extension\\Protobuf\\SchemaState", sizeof("RatchetRelay\\Extension\\Protobuf\\SchemaState")-1, 1);
	zend_declare_typed_property(class_entry, property_state_name, &property_state_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_state_class_RatchetRelay_Extension_Protobuf_SchemaState, 0, 0));
	zend_string_release_ex(property_state_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_ProtobufSchema(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Extension\\Protobuf", "ProtobufSchema", class_RatchetRelay_Extension_Protobuf_ProtobufSchema_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_version_default_value;
	ZVAL_UNDEF(&property_version_default_value);
	zend_string *property_version_name = zend_string_init("version", sizeof("version") - 1, true);
	zend_declare_typed_property(class_entry, property_version_name, &property_version_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_version_name, true);

	zval property_state_default_value;
	ZVAL_UNDEF(&property_state_default_value);
	zend_string *property_state_name = zend_string_init("state", sizeof("state") - 1, true);
	zend_string *property_state_class_RatchetRelay_Extension_Protobuf_SchemaState = zend_string_init("RatchetRelay\\Extension\\Protobuf\\SchemaState", sizeof("RatchetRelay\\Extension\\Protobuf\\SchemaState")-1, 1);
	zend_declare_typed_property(class_entry, property_state_name, &property_state_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_state_class_RatchetRelay_Extension_Protobuf_SchemaState, 0, 0));
	zend_string_release_ex(property_state_name, true);

	zval property_rootMessage_default_value;
	ZVAL_UNDEF(&property_rootMessage_default_value);
	zend_string *property_rootMessage_name = zend_string_init("rootMessage", sizeof("rootMessage") - 1, true);
	zend_declare_typed_property(class_entry, property_rootMessage_name, &property_rootMessage_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_rootMessage_name, true);

	zval property_files_default_value;
	ZVAL_UNDEF(&property_files_default_value);
	zend_string *property_files_name = zend_string_init("files", sizeof("files") - 1, true);
	zend_declare_typed_property(class_entry, property_files_name, &property_files_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_files_name, true);

	return class_entry;
}

#if defined(HAVE_RATCHET_PROTOBUF)
static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_CompiledSchema(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Extension\\Protobuf", "CompiledSchema", class_RatchetRelay_Extension_Protobuf_CompiledSchema_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES|ZEND_ACC_NOT_SERIALIZABLE;
#endif

	zval property_rootMessage_default_value;
	ZVAL_UNDEF(&property_rootMessage_default_value);
	zend_string *property_rootMessage_name = zend_string_init("rootMessage", sizeof("rootMessage") - 1, true);
	zend_declare_typed_property(class_entry, property_rootMessage_name, &property_rootMessage_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_rootMessage_name, true);

	zval property_versions_default_value;
	ZVAL_UNDEF(&property_versions_default_value);
	zend_string *property_versions_name = zend_string_init("versions", sizeof("versions") - 1, true);
	zend_declare_typed_property(class_entry, property_versions_name, &property_versions_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_versions_name, true);

	return class_entry;
}
#endif

static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_ViolationCode(void)
{
	zend_class_entry *class_entry = zend_register_internal_enum("RatchetRelay\\Extension\\Protobuf\\ViolationCode", IS_UNDEF, NULL);

	zend_enum_add_case_cstr(class_entry, "Malformed", NULL);

	zend_enum_add_case_cstr(class_entry, "UnknownField", NULL);

	zend_enum_add_case_cstr(class_entry, "WireType", NULL);

	zend_enum_add_case_cstr(class_entry, "UnknownEnum", NULL);

	zend_enum_add_case_cstr(class_entry, "Utf8", NULL);

	zend_enum_add_case_cstr(class_entry, "Range", NULL);

	zend_enum_add_case_cstr(class_entry, "RepeatedSingular", NULL);

	zend_enum_add_case_cstr(class_entry, "Oneof", NULL);

	zend_enum_add_case_cstr(class_entry, "Depth", NULL);

	zend_enum_add_case_cstr(class_entry, "NoVersion", NULL);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Extension_Protobuf_MessageViolation(void)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Extension\\Protobuf", "MessageViolation", class_RatchetRelay_Extension_Protobuf_MessageViolation_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, NULL, ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES);
#else
	class_entry = zend_register_internal_class_ex(&ce, NULL);
	class_entry->ce_flags |= ZEND_ACC_FINAL|ZEND_ACC_NO_DYNAMIC_PROPERTIES;
#endif

	zval property_code_default_value;
	ZVAL_UNDEF(&property_code_default_value);
	zend_string *property_code_class_RatchetRelay_Extension_Protobuf_ViolationCode = zend_string_init("RatchetRelay\\Extension\\Protobuf\\ViolationCode", sizeof("RatchetRelay\\Extension\\Protobuf\\ViolationCode")-1, 1);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_CODE), &property_code_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_code_class_RatchetRelay_Extension_Protobuf_ViolationCode, 0, 0));

	zval property_field_default_value;
	ZVAL_UNDEF(&property_field_default_value);
	zend_string *property_field_name = zend_string_init("field", sizeof("field") - 1, true);
	zend_declare_typed_property(class_entry, property_field_name, &property_field_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_field_name, true);

	zval property_path_default_value;
	ZVAL_UNDEF(&property_path_default_value);
	zend_declare_typed_property(class_entry, ZSTR_KNOWN(ZEND_STR_PATH), &property_path_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));

	zval property_offset_default_value;
	ZVAL_UNDEF(&property_offset_default_value);
	zend_string *property_offset_name = zend_string_init("offset", sizeof("offset") - 1, true);
	zend_declare_typed_property(class_entry, property_offset_name, &property_offset_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_offset_name, true);

	zval property_text_default_value;
	ZVAL_UNDEF(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, true);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_text_name, true);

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
	zend_declare_typed_property(class_entry, property_errorCode_name, &property_errorCode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_errorCode_class_RatchetRelay_Exception_ErrorCode, 0, 0));
	zend_string_release_ex(property_errorCode_name, true);

	zval property_rawCode_default_value;
	ZVAL_UNDEF(&property_rawCode_default_value);
	zend_string *property_rawCode_name = zend_string_init("rawCode", sizeof("rawCode") - 1, true);
	zend_declare_typed_property(class_entry, property_rawCode_name, &property_rawCode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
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
	zend_declare_typed_property(class_entry, property_extension_name, &property_extension_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_extension_name, true);

	zval property_extensionCode_default_value;
	ZVAL_UNDEF(&property_extensionCode_default_value);
	zend_string *property_extensionCode_name = zend_string_init("extensionCode", sizeof("extensionCode") - 1, true);
	zend_declare_typed_property(class_entry, property_extensionCode_name, &property_extensionCode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_extensionCode_name, true);

	zval property_text_default_value;
	ZVAL_UNDEF(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, true);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_text_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_SubscriptionEndedException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "SubscriptionEndedException", class_RatchetRelay_Exception_SubscriptionEndedException_methods);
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
	zend_declare_typed_property(class_entry, property_errorCode_name, &property_errorCode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_errorCode_class_RatchetRelay_Exception_ErrorCode, 0, MAY_BE_NULL));
	zend_string_release_ex(property_errorCode_name, true);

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
	zend_declare_typed_property(class_entry, property_topicName_name, &property_topicName_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_topicName_name, true);

	zval property_topicId_default_value;
	ZVAL_UNDEF(&property_topicId_default_value);
	zend_string *property_topicId_name = zend_string_init("topicId", sizeof("topicId") - 1, true);
	zend_declare_typed_property(class_entry, property_topicId_name, &property_topicId_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_topicId_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_ChangePendingException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "ChangePendingException", class_RatchetRelay_Exception_ChangePendingException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_FoundingIncompleteException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "FoundingIncompleteException", class_RatchetRelay_Exception_FoundingIncompleteException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_committedNodes_default_value;
	ZVAL_UNDEF(&property_committedNodes_default_value);
	zend_string *property_committedNodes_name = zend_string_init("committedNodes", sizeof("committedNodes") - 1, true);
	zend_declare_typed_property(class_entry, property_committedNodes_name, &property_committedNodes_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_ARRAY));
	zend_string_release_ex(property_committedNodes_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_LeaderTransferFailedException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "LeaderTransferFailedException", class_RatchetRelay_Exception_LeaderTransferFailedException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_group_default_value;
	ZVAL_UNDEF(&property_group_default_value);
	zend_string *property_group_name = zend_string_init("group", sizeof("group") - 1, true);
	zend_declare_typed_property(class_entry, property_group_name, &property_group_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_group_name, true);

	zval property_leader_default_value;
	ZVAL_UNDEF(&property_leader_default_value);
	zend_string *property_leader_name = zend_string_init("leader", sizeof("leader") - 1, true);
	zend_string *property_leader_class_RatchetRelay_Cluster_NodeInfo = zend_string_init("RatchetRelay\\Cluster\\\116odeInfo", sizeof("RatchetRelay\\Cluster\\\116odeInfo")-1, 1);
	zend_declare_typed_property(class_entry, property_leader_name, &property_leader_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_leader_class_RatchetRelay_Cluster_NodeInfo, 0, MAY_BE_NULL));
	zend_string_release_ex(property_leader_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_NodeHoldsMemberListException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "NodeHoldsMemberListException", class_RatchetRelay_Exception_NodeHoldsMemberListException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_node_default_value;
	ZVAL_UNDEF(&property_node_default_value);
	zend_string *property_node_name = zend_string_init("node", sizeof("node") - 1, true);
	zend_string *property_node_class_RatchetRelay_NodeAddress = zend_string_init("RatchetRelay\\\116odeAddress", sizeof("RatchetRelay\\\116odeAddress")-1, 1);
	zend_declare_typed_property(class_entry, property_node_name, &property_node_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_CLASS(property_node_class_RatchetRelay_NodeAddress, 0, 0));
	zend_string_release_ex(property_node_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_ExtensionCommandException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "ExtensionCommandException", class_RatchetRelay_Exception_ExtensionCommandException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_extension_default_value;
	ZVAL_UNDEF(&property_extension_default_value);
	zend_string *property_extension_name = zend_string_init("extension", sizeof("extension") - 1, true);
	zend_declare_typed_property(class_entry, property_extension_name, &property_extension_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_extension_name, true);

	zval property_op_default_value;
	ZVAL_UNDEF(&property_op_default_value);
	zend_string *property_op_name = zend_string_init("op", sizeof("op") - 1, true);
	zend_declare_typed_property(class_entry, property_op_name, &property_op_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_op_name, true);

	zval property_commandCode_default_value;
	ZVAL_UNDEF(&property_commandCode_default_value);
	zend_string *property_commandCode_name = zend_string_init("commandCode", sizeof("commandCode") - 1, true);
	zend_declare_typed_property(class_entry, property_commandCode_name, &property_commandCode_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_commandCode_name, true);

	zval property_text_default_value;
	ZVAL_UNDEF(&property_text_default_value);
	zend_string *property_text_name = zend_string_init("text", sizeof("text") - 1, true);
	zend_declare_typed_property(class_entry, property_text_name, &property_text_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_text_name, true);

	return class_entry;
}

static zend_class_entry *register_class_RatchetRelay_Exception_SchemaCompileException(zend_class_entry *class_entry_RatchetRelay_Exception_RatchetException)
{
	zend_class_entry ce, *class_entry;

	INIT_NS_CLASS_ENTRY(ce, "RatchetRelay\\Exception", "SchemaCompileException", class_RatchetRelay_Exception_SchemaCompileException_methods);
#if (PHP_VERSION_ID >= 80400)
	class_entry = zend_register_internal_class_with_flags(&ce, class_entry_RatchetRelay_Exception_RatchetException, ZEND_ACC_FINAL);
#else
	class_entry = zend_register_internal_class_ex(&ce, class_entry_RatchetRelay_Exception_RatchetException);
	class_entry->ce_flags |= ZEND_ACC_FINAL;
#endif

	zval property_sourceFile_default_value;
	ZVAL_UNDEF(&property_sourceFile_default_value);
	zend_string *property_sourceFile_name = zend_string_init("sourceFile", sizeof("sourceFile") - 1, true);
	zend_declare_typed_property(class_entry, property_sourceFile_name, &property_sourceFile_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING|MAY_BE_NULL));
	zend_string_release_ex(property_sourceFile_name, true);

	zval property_sourceLine_default_value;
	ZVAL_UNDEF(&property_sourceLine_default_value);
	zend_string *property_sourceLine_name = zend_string_init("sourceLine", sizeof("sourceLine") - 1, true);
	zend_declare_typed_property(class_entry, property_sourceLine_name, &property_sourceLine_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_sourceLine_name, true);

	zval property_sourceColumn_default_value;
	ZVAL_UNDEF(&property_sourceColumn_default_value);
	zend_string *property_sourceColumn_name = zend_string_init("sourceColumn", sizeof("sourceColumn") - 1, true);
	zend_declare_typed_property(class_entry, property_sourceColumn_name, &property_sourceColumn_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_LONG));
	zend_string_release_ex(property_sourceColumn_name, true);

	zval property_subject_default_value;
	ZVAL_UNDEF(&property_subject_default_value);
	zend_string *property_subject_name = zend_string_init("subject", sizeof("subject") - 1, true);
	zend_declare_typed_property(class_entry, property_subject_name, &property_subject_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_subject_name, true);

	zval property_reason_default_value;
	ZVAL_UNDEF(&property_reason_default_value);
	zend_string *property_reason_name = zend_string_init("reason", sizeof("reason") - 1, true);
	zend_declare_typed_property(class_entry, property_reason_name, &property_reason_default_value, ZEND_ACC_PRIVATE|ZEND_ACC_READONLY, NULL, (zend_type) ZEND_TYPE_INIT_MASK(MAY_BE_STRING));
	zend_string_release_ex(property_reason_name, true);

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

	zend_enum_add_case_cstr(class_entry, "Stopping", NULL);

	return class_entry;
}
