--TEST--
The extension has classes only, in the RatchetRelay namespace
--EXTENSIONS--
ratchet
--FILE--
<?php
$ext = new ReflectionExtension('ratchet');
var_dump(count($ext->getFunctions()));
$names = array_keys($ext->getClasses());
sort($names);
echo implode("\n", $names), "\n";
var_dump(ini_get('ratchet.persistent'), ini_get('ratchet.max_persistent'));
?>
--EXPECT--
int(0)
RatchetRelay\Admin\AclAction
RatchetRelay\Admin\AclChange
RatchetRelay\Admin\AclRule
RatchetRelay\Admin\AclTable
RatchetRelay\Admin\Acls
RatchetRelay\Admin\AclsInterface
RatchetRelay\Admin\Admin
RatchetRelay\Admin\AdminInterface
RatchetRelay\Admin\AlterImpact
RatchetRelay\Admin\DropImpact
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
RatchetRelay\Client
RatchetRelay\ClientInterface
RatchetRelay\Exception\ConnectionException
RatchetRelay\Exception\CreatedButNotReadException
RatchetRelay\Exception\ErrorCode
RatchetRelay\Exception\RatchetException
RatchetRelay\Exception\RejectedException
RatchetRelay\Exception\ServerException
RatchetRelay\Exception\StaleVersionException
RatchetRelay\Exception\TlsException
RatchetRelay\Messaging\Message
RatchetRelay\Messaging\MessageId
RatchetRelay\Messaging\PublishResult
RatchetRelay\NodeAddress
RatchetRelay\ServerLimits
RatchetRelay\TlsConfig
string(1) "1"
string(2) "-1"
