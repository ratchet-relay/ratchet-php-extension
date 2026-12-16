--TEST--
Admin: topics on a server
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
use RatchetRelay\Admin\{Encryption, ExtensionChange, Retention, TopicChange, TopicOptions, TopicSetting};
use RatchetRelay\Exception\{ServerException, StaleVersionException};

require __DIR__ . '/server.inc';

function attempt(callable $f): void
{
    try {
        ratchet_test_busy($f);
        echo "no error\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' ', $e->errorCode()->name, "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

$client = ratchet_test_client(persistent: false);
$topics = $client->admin()->topics();
$name = 'php-admin-topics';

try {
    ratchet_test_busy(fn() => $topics->delete($name));
} catch (ServerException $e) {
}

$info = ratchet_test_busy(fn() => $topics->create($name, new TopicOptions(
    partitions: 1,
    maxMessageBytes: 4096,
    retention: Retention::ofMillis(3600000),
    encryption: Encryption::Off,
)));
var_dump($info->name(), $info->id() > 0, $info->group(), $info->partitions(), $info->maxMessageBytes(), $info->segmentBytes() > 0);
var_dump($info->retention()->milliseconds(), $info->messageCount(), $info->isEncrypted(), $info->settingsVersion(), $info->extensionVersion(), $info->extensions());

attempt(fn() => $topics->create($name));
attempt(fn() => $topics->create('not a topic'));

var_dump($topics->get($name) == $info, $topics->get('php-no-such-topic'));
attempt(fn() => $topics->get('php-*'));
var_dump(in_array($name, array_map(fn($t) => $t->name(), $topics->list()), true));
var_dump(array_map(fn($t) => $t->name(), $topics->list('php-admin-*')), $topics->list('php-nothing-*'));

/* A preview changes nothing. */
$impact = ratchet_test_busy(fn() => $topics->previewUpdate(new TopicChange($info, retention: Retention::ofMillis(1000), maxMessageBytes: 2048)));
var_dump($impact->topicId() === $info->id(), $impact->settingsVersion(), $impact->changed(), $impact->reductions());
var_dump($impact->oldRetention()->milliseconds(), $impact->newRetention()->milliseconds(), $impact->oldMaxMessageBytes(), $impact->newMaxMessageBytes(), $impact->isMeasured());
var_dump($topics->get($name)->maxMessageBytes());

$impact = ratchet_test_busy(fn() => $topics->update(new TopicChange($info, retention: Retention::forever())));
var_dump($impact->settingsVersion(), $impact->changed(), $impact->reductions(), $impact->newRetention()->isForever());
attempt(fn() => $topics->update(new TopicChange($info, maxMessageBytes: 2048)));
$info = $topics->get($name);
var_dump($info->retention()->isForever(), $info->settingsVersion());
var_dump(ratchet_test_busy(fn() => $topics->update(new TopicChange($info, maxMessageBytes: 2048)))->reductions() == [TopicSetting::MaxMessageBytes]);

/* Sample: nothing, then a message, then one whose value does not fit. */
var_dump($topics->sample($name));
$message = new RatchetRelay\Messaging\OutgoingMessage(RatchetRelay\Messaging\MessageId::random(), str_repeat('v', 1000), ['trace-id' => 'abc', '42' => 'n']);
ratchet_test_busy(fn() => $client->send($name, $message));
$sample = $topics->sample($name);
var_dump($sample->sequence(), $sample->messageId() == $message->id(), $sample->value() === $message->value(), $sample->valueSize(), $sample->schemaVersion());
var_dump($sample->headers(), $sample->header('trace-id'), $sample->header('42'));
var_dump(abs($sample->commitTime()->getTimestamp() - time()) < 300, $sample->commitTime()->getTimezone()->getName());
$sample = $topics->sample($name, 100);
/* The value is left out, the headers are not. */
var_dump($sample->value(), $sample->valueSize(), $sample->headers() === $message->headers());
attempt(fn() => $topics->sample($name, 0));
attempt(fn() => $topics->sample('php-no-such-topic'));

/* Extensions that no node has. */
attempt(fn() => $topics->previewExtensions(new ExtensionChange($info, enable: ['rr_no_such_extension'])));
attempt(fn() => $topics->changeExtensions(new ExtensionChange($info, enable: ['rr_no_such_extension'])));
attempt(fn() => $client->admin()->extensions()->call('rr_no_such_extension', 'op', $name, 'body'));
attempt(fn() => $client->admin()->extensions()->call('rr_no_such_extension', 'op'));
attempt(fn() => $client->admin()->extensions()->call('', 'op'));

$preview = ratchet_test_busy(fn() => $topics->previewDelete($name));
var_dump($preview->topicId() === $info->id(), $preview->partitions(), $preview->messageCount(), $preview->bytes() > 0, $preview->deletedGroup(), $preview->isMeasured());
var_dump($topics->get($name) !== null);
var_dump(ratchet_test_busy(fn() => $topics->delete($name)) == $preview, $topics->get($name));
attempt(fn() => $topics->delete($name));

$client->close();
attempt(fn() => $topics->list());
attempt(fn() => $client->admin());
?>
--EXPECT--
string(16) "php-admin-topics"
bool(true)
string(7) "default"
int(1)
int(4096)
bool(true)
int(3600000)
int(0)
bool(false)
int(1)
int(1)
array(0) {
}
RatchetRelay\Exception\ServerException: create topic php-admin-topics: the topic exists (code 3) TopicExists
ValueError: create topic not a topic: an argument is not valid
bool(true)
NULL
ValueError: RatchetRelay\Admin\Topics::get(): Argument #1 ($name) must be a topic name, not a pattern
bool(true)
array(1) {
  [0]=>
  string(16) "php-admin-topics"
}
array(0) {
}
bool(true)
int(1)
array(2) {
  [0]=>
  enum(RatchetRelay\Admin\TopicSetting::Retention)
  [1]=>
  enum(RatchetRelay\Admin\TopicSetting::MaxMessageBytes)
}
array(2) {
  [0]=>
  enum(RatchetRelay\Admin\TopicSetting::Retention)
  [1]=>
  enum(RatchetRelay\Admin\TopicSetting::MaxMessageBytes)
}
int(3600000)
int(1000)
int(4096)
int(2048)
bool(true)
int(4096)
int(2)
array(1) {
  [0]=>
  enum(RatchetRelay\Admin\TopicSetting::Retention)
}
array(0) {
}
bool(true)
RatchetRelay\Exception\StaleVersionException: alter topic php-admin-topics: the topic settings changed: read them and try again
bool(true)
int(2)
bool(true)
NULL
int(1)
bool(true)
bool(true)
int(1000)
int(0)
array(2) {
  ["trace-id"]=>
  string(3) "abc"
  [42]=>
  string(1) "n"
}
string(3) "abc"
string(1) "n"
bool(true)
string(6) "+00:00"
NULL
int(1000)
bool(true)
ValueError: RatchetRelay\Admin\Topics::sample(): Argument #2 ($budgetBytes) must be from 1 to 4294967295
RatchetRelay\Exception\ServerException: sample topic php-no-such-topic: unknown topic (code 11) UnknownTopic
RatchetRelay\Exception\ServerException: preview the change of the extensions of topic php-admin-topics: an extension is not loaded on a node (code 23) ExtMissing
RatchetRelay\Exception\ServerException: change the extensions of topic php-admin-topics: an extension is not loaded on a node (code 23) ExtMissing
RatchetRelay\Exception\ServerException: call rr_no_such_extension op on topic php-admin-topics: no such extension or op, or it is not enabled on the topic (code 24) ExtUnknownOp
RatchetRelay\Exception\ServerException: call rr_no_such_extension op: no such extension or op, or it is not enabled on the topic (code 24) ExtUnknownOp
ValueError: RatchetRelay\Admin\Extensions::call(): Argument #1 ($extension) must have 1 to 63 bytes
bool(true)
int(1)
int(1)
bool(true)
NULL
bool(true)
bool(true)
bool(true)
NULL
RatchetRelay\Exception\ServerException: drop topic php-admin-topics: unknown topic (code 11) UnknownTopic
Error: RatchetRelay\Client is closed
Error: RatchetRelay\Client is closed
