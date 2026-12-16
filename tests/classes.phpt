--TEST--
The extension has classes only, in the RatchetRelay namespace
--EXTENSIONS--
ratchet
--FILE--
<?php
$ext = new ReflectionExtension('ratchet');
var_dump(count($ext->getFunctions()));
/* Two classes are there only in a build with --enable-ratchet-protobuf: both or none. */
$optional = ['RatchetRelay\\Extension\\Protobuf\\CompiledSchema', 'RatchetRelay\\Extension\\Protobuf\\ProtobufSchemas'];
$names = array_keys($ext->getClasses());
var_dump(in_array(count(array_intersect($names, $optional)), [0, 2], true));
$names = array_diff($names, $optional);
sort($names);
echo implode("\n", $names), "\n";

/* Every interface declares its methods, on every PHP version. */
foreach ($ext->getClasses() as $class) {
    if ($class->isInterface() && count($class->getMethods()) === 0) {
        echo $class->getName(), " has no methods\n";
    }
}

var_dump(ini_get('ratchet.persistent'), ini_get('ratchet.max_persistent'));
?>
--EXPECT--
int(0)
bool(true)
RatchetRelay\Admin\AclAction
RatchetRelay\Admin\AclChange
RatchetRelay\Admin\AclRule
RatchetRelay\Admin\AclTable
RatchetRelay\Admin\Acls
RatchetRelay\Admin\AclsInterface
RatchetRelay\Admin\Admin
RatchetRelay\Admin\AdminInterface
RatchetRelay\Admin\DeleteImpact
RatchetRelay\Admin\Encryption
RatchetRelay\Admin\ExtensionChange
RatchetRelay\Admin\ExtensionImpact
RatchetRelay\Admin\ExtensionReply
RatchetRelay\Admin\Extensions
RatchetRelay\Admin\ExtensionsInterface
RatchetRelay\Admin\Retention
RatchetRelay\Admin\SampledMessage
RatchetRelay\Admin\TopicChange
RatchetRelay\Admin\TopicInfo
RatchetRelay\Admin\TopicOptions
RatchetRelay\Admin\TopicSetting
RatchetRelay\Admin\Topics
RatchetRelay\Admin\TopicsInterface
RatchetRelay\Admin\UpdateImpact
RatchetRelay\Client
RatchetRelay\ClientInterface
RatchetRelay\Cluster\Cluster
RatchetRelay\Cluster\ClusterFounder
RatchetRelay\Cluster\ClusterHealth
RatchetRelay\Cluster\ClusterInterface
RatchetRelay\Cluster\ClusterSettings
RatchetRelay\Cluster\DataGroupInfo
RatchetRelay\Cluster\DataGroups
RatchetRelay\Cluster\DataGroupsInterface
RatchetRelay\Cluster\HealthReason
RatchetRelay\Cluster\HealthState
RatchetRelay\Cluster\NodeHealth
RatchetRelay\Cluster\NodeInfo
RatchetRelay\Cluster\Nodes
RatchetRelay\Cluster\NodesInterface
RatchetRelay\Cluster\SettingResult
RatchetRelay\Cluster\Settings
RatchetRelay\Cluster\SettingsInterface
RatchetRelay\Cluster\WaitFor
RatchetRelay\Exception\ChangePendingException
RatchetRelay\Exception\ConnectionException
RatchetRelay\Exception\CreatedButNotReadException
RatchetRelay\Exception\ErrorCode
RatchetRelay\Exception\ExtensionCommandException
RatchetRelay\Exception\FoundingIncompleteException
RatchetRelay\Exception\LeaderTransferFailedException
RatchetRelay\Exception\NodeHoldsMemberListException
RatchetRelay\Exception\RatchetException
RatchetRelay\Exception\RejectedException
RatchetRelay\Exception\SchemaCompileException
RatchetRelay\Exception\ServerException
RatchetRelay\Exception\StaleVersionException
RatchetRelay\Exception\SubscriptionEndedException
RatchetRelay\Exception\TlsException
RatchetRelay\Extension\Protobuf\MessageViolation
RatchetRelay\Extension\Protobuf\ProtobufSchema
RatchetRelay\Extension\Protobuf\ProtobufSchemasInterface
RatchetRelay\Extension\Protobuf\SchemaState
RatchetRelay\Extension\Protobuf\SchemaVersion
RatchetRelay\Extension\Protobuf\ViolationCode
RatchetRelay\Messaging\Batch
RatchetRelay\Messaging\IncomingMessage
RatchetRelay\Messaging\MessageId
RatchetRelay\Messaging\OutgoingMessage
RatchetRelay\Messaging\PublishResult
RatchetRelay\Messaging\SeekPosition
RatchetRelay\Messaging\StartPosition
RatchetRelay\Messaging\SubscribeOptions
RatchetRelay\Messaging\Subscription
RatchetRelay\NodeAddress
RatchetRelay\ServerLimits
RatchetRelay\TlsConfig
string(1) "1"
string(2) "-1"
