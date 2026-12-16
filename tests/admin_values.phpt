--TEST--
Admin: the value classes, and a fake of the interfaces without a server
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\{ClientInterface, ServerLimits};
use RatchetRelay\Admin\{AclAction, AclChange, AclRule, AclsInterface, AclTable, AdminInterface, UpdateImpact, DeleteImpact, Encryption, ExtensionChange, ExtensionImpact, ExtensionReply, ExtensionsInterface, Retention, SampledMessage, TopicChange, TopicInfo, TopicOptions, TopicSetting, TopicsInterface};
use RatchetRelay\Messaging\{OutgoingMessage, MessageId, PublishResult};

$r = Retention::ofMillis(60000);
var_dump($r->milliseconds(), $r->isForever(), $r->isServerDefault());
$r = Retention::forever();
var_dump($r->milliseconds(), $r->isForever(), $r->isServerDefault());
$r = Retention::serverDefault();
var_dump($r->milliseconds(), $r->isForever(), $r->isServerDefault());

$o = new TopicOptions();
var_dump($o->partitions(), $o->maxMessageBytes(), $o->segmentBytes(), $o->retention(), $o->encryption(), $o->group(), $o->isNewGroup(), $o->extensions());
$o = new TopicOptions(partitions: 3, retention: Retention::forever(), encryption: Encryption::On, group: 'g1', newGroup: true, extensions: ['x' => 'rr_protobuf']);
var_dump($o->partitions(), $o->retention()->isForever(), $o->encryption(), $o->group(), $o->isNewGroup(), $o->extensions());

/* Every result value can be made by hand. */
$info = new TopicInfo('orders', 7, 'default', 1, 1048576, 1073741824, Retention::forever(), 12, false, 3, 2, ['rr_protobuf']);
var_dump($info->name(), $info->id(), $info->settingsVersion(), $info->extensionVersion(), $info->extensions());
$limits = new ServerLimits(maxMessageBytes: 1, maxFrameBytes: 2, transactionMaxBytes: 3, transactionMaxMessages: 4, transactionTimeoutMs: 5);
var_dump($limits->transactionTimeoutMs(), $limits->maxInFlight());
$piped = new ServerLimits(1, 2, 3, 4, 5, 16);
var_dump($piped->transactionTimeoutMs(), $piped->maxInFlight());
$alter = new UpdateImpact(7, 4, [TopicSetting::Retention], [], Retention::forever(), Retention::ofMillis(1000), 1, 1, 2, 2, 0, 0, 0, true);
var_dump($alter->changed(), $alter->newRetention()->milliseconds(), $alter->isMeasured());
$drop = new DeleteImpact(7, 1, 12, 4096, 0, 0, 0, 0, 0, null, 0, true);
var_dump($drop->messageCount(), $drop->deletedGroup());
$ext = new ExtensionImpact(7, 3, 1, 0, 1);
var_dump($ext->enabledCount());
$sample = new SampledMessage(5, new DateTimeImmutable('@1700000000.123456'), MessageId::fromParts('a'), null, 99, 0);
var_dump($sample->sequence(), $sample->commitTime()->format('U.u'), $sample->value(), $sample->valueSize());
var_dump($sample->headers(), $sample->header('trace-id'));
/* Any number of headers and any names, the broker's too; case matters in header(). */
$sample = new SampledMessage(5, new DateTimeImmutable('@1700000000.123456'), MessageId::fromParts('a'), 'v', 1, 0, ['trace-id' => 'abc', 'rr.hop' => '', '42' => 'n']);
var_dump($sample->headers(), $sample->header('trace-id'), $sample->header('Trace-Id'), $sample->header('42'), $sample->header('none'));
/* A value made by hand keeps a name that repeats in another case; header() finds the first. */
$sample = new SampledMessage(5, new DateTimeImmutable('@1700000000'), MessageId::fromParts('a'), null, 0, 0, ['Trace-Id' => 'first', 'trace-id' => 'second']);
var_dump(count($sample->headers()), $sample->header('TRACE-ID'), $sample->header('trace-id'));
foreach ([['trace-id' => 7], [42 => null]] as $bad) {
    try {
        new SampledMessage(5, new DateTimeImmutable('@1700000000'), MessageId::fromParts('a'), null, 0, 0, $bad);
    } catch (TypeError $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}
$table = new AclTable(9, [new AclRule('spiffe://example.org/a', 'orders', [AclAction::Publish])]);
var_dump($table->version(), $table->rules()[0]->topicPattern(), $table->rules()[0]->actions());
$reply = new ExtensionReply(0, '', 'body');
var_dump($reply->body());

$change = new TopicChange($info, maxMessageBytes: 2048);
var_dump($change->topic(), $change->expectedVersion(), $change->retention(), $change->maxMessageBytes(), $change->segmentBytes());
$change = new ExtensionChange($info, enable: ['a'], disable: ['b', 'c']);
var_dump($change->topic(), $change->expectedVersion(), $change->enable(), $change->disable());

$acl = new AclChange($table);
var_dump($acl->grant('p', 't', AclAction::Publish) === $acl);

$bad = [
    fn() => Retention::ofMillis(0),
    fn() => new TopicOptions(partitions: 0),
    fn() => new TopicOptions(maxMessageBytes: 0),
    fn() => new TopicOptions(segmentBytes: -1),
    fn() => new TopicOptions(group: ''),
    fn() => new TopicOptions(newGroup: true),
    fn() => new TopicOptions(extensions: ['a', 'a']),
    fn() => new TopicOptions(extensions: ['a', 1]),
    fn() => new TopicOptions(extensions: ['']),
    fn() => new TopicOptions(extensions: array_map(fn($i) => "e$i", range(1, 9))),
    fn() => new TopicChange($info),
    fn() => new TopicChange($info, retention: Retention::serverDefault()),
    fn() => new TopicChange($info, maxMessageBytes: 0),
    fn() => new TopicChange($info, segmentBytes: 0),
    fn() => new ExtensionChange($info),
    fn() => new ExtensionChange($info, enable: ['a'], disable: ['a']),
    fn() => new TopicInfo('orders'),
    fn() => new ExtensionImpact(7, 3, 1, 0, 'many'),
    fn() => $acl->grant('', 't', AclAction::Publish),
    fn() => $acl->grant('p', str_repeat('t', 257), AclAction::Publish),
    fn() => $acl->grant('p', 't'),
    fn() => $acl->revoke('p', 't', 'Publish'),
    fn() => $acl->removePrincipal(''),
    function () use ($table) {
        $c = new AclChange($table);
        for ($i = 0; $i < 65; $i++) {
            $c->removePrincipal("p$i");
        }
    },
];

foreach ($bad as $f) {
    try {
        $f();
        echo "no error\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

/* Code that takes the interfaces can be tested with fakes. */
final class FakeTopics implements TopicsInterface
{
    public function __construct(private array $topics) {}
    public function create(string $name, ?TopicOptions $options = null): TopicInfo { throw new LogicException('not faked'); }
    public function get(string $name): ?TopicInfo { return $this->topics[$name] ?? null; }
    public function list(?string $pattern = null): array { return array_values($this->topics); }
    public function update(TopicChange $change): UpdateImpact { throw new LogicException('not faked'); }
    public function previewUpdate(TopicChange $change): UpdateImpact { throw new LogicException('not faked'); }
    public function delete(string $name): DeleteImpact { throw new LogicException('not faked'); }
    public function previewDelete(string $name): DeleteImpact { throw new LogicException('not faked'); }
    public function changeExtensions(ExtensionChange $change): ExtensionImpact { throw new LogicException('not faked'); }
    public function previewExtensions(ExtensionChange $change): ExtensionImpact { throw new LogicException('not faked'); }
    public function sample(string $name, ?int $budgetBytes = null): ?SampledMessage { return null; }
}

final class FakeAdmin implements AdminInterface
{
    public function __construct(private TopicsInterface $topics) {}
    public function topics(): TopicsInterface { return $this->topics; }
    public function acls(): AclsInterface { throw new LogicException('not faked'); }
    public function extensions(): ExtensionsInterface { throw new LogicException('not faked'); }
}

final class FakeClient implements ClientInterface
{
    public array $sent = [];
    public function __construct(private AdminInterface $admin, private ServerLimits $limits) {}
    public function send(string $topic, OutgoingMessage $message): PublishResult { $this->sent[] = [$topic, $message->value()]; return PublishResult::Published; }
    public function serverLimits(): ServerLimits { return $this->limits; }
    public function admin(): AdminInterface { return $this->admin; }
    public function cluster(): RatchetRelay\Cluster\ClusterInterface { throw new LogicException('not faked'); }
    public function subscribe(string $topic, string $name, ?RatchetRelay\Messaging\SubscribeOptions $options = null): RatchetRelay\Messaging\Subscription { throw new LogicException('not faked'); }
    public function close(): void {}
}

function publish_if_topic_exists(ClientInterface $client, string $topic, string $value): bool
{
    if ($client->admin()->topics()->get($topic) === null) {
        return false;
    }

    return $client->send($topic, new OutgoingMessage(MessageId::random(), $value)) === PublishResult::Published;
}

$fake = new FakeClient(new FakeAdmin(new FakeTopics(['orders' => $info])), $limits);
var_dump(publish_if_topic_exists($fake, 'orders', 'v1'), publish_if_topic_exists($fake, 'missing', 'v2'), $fake->sent);
var_dump(is_subclass_of(RatchetRelay\Client::class, ClientInterface::class), is_subclass_of(RatchetRelay\Admin\Topics::class, TopicsInterface::class));
?>
--EXPECT--
int(60000)
bool(false)
bool(false)
NULL
bool(true)
bool(false)
NULL
bool(false)
bool(true)
NULL
NULL
NULL
NULL
enum(RatchetRelay\Admin\Encryption::ServerDefault)
NULL
bool(false)
array(0) {
}
int(3)
bool(true)
enum(RatchetRelay\Admin\Encryption::On)
string(2) "g1"
bool(true)
array(1) {
  [0]=>
  string(11) "rr_protobuf"
}
string(6) "orders"
int(7)
int(3)
int(2)
array(1) {
  [0]=>
  string(11) "rr_protobuf"
}
int(5)
int(1)
int(5)
int(16)
array(1) {
  [0]=>
  enum(RatchetRelay\Admin\TopicSetting::Retention)
}
int(1000)
bool(true)
int(12)
NULL
int(1)
int(5)
string(17) "1700000000.123456"
NULL
int(99)
array(0) {
}
NULL
array(3) {
  ["trace-id"]=>
  string(3) "abc"
  ["rr.hop"]=>
  string(0) ""
  [42]=>
  string(1) "n"
}
string(3) "abc"
string(3) "abc"
string(1) "n"
NULL
int(2)
string(5) "first"
string(5) "first"
TypeError: RatchetRelay\Admin\SampledMessage::__construct(): Argument #7 ($headers) must have string values, int given for "trace-id"
TypeError: RatchetRelay\Admin\SampledMessage::__construct(): Argument #7 ($headers) must have string values, null given for "42"
int(9)
string(6) "orders"
array(1) {
  [0]=>
  enum(RatchetRelay\Admin\AclAction::Publish)
}
string(4) "body"
string(6) "orders"
int(3)
NULL
int(2048)
NULL
string(6) "orders"
int(2)
array(1) {
  [0]=>
  string(1) "a"
}
array(2) {
  [0]=>
  string(1) "b"
  [1]=>
  string(1) "c"
}
bool(true)
ValueError: RatchetRelay\Admin\Retention::ofMillis(): Argument #1 ($milliseconds) must be 1 or more
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #1 ($partitions) must be from 1 to 4294967295
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #2 ($maxMessageBytes) must be 1 or more
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #3 ($segmentBytes) must be 1 or more
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #6 ($group) must have 1 to 255 bytes
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #7 ($newGroup) must be false without a group name
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #8 ($extensions) names "a" twice
TypeError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #8 ($extensions) must hold only strings, int found
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #8 ($extensions) must hold extension names of 1 to 63 bytes
ValueError: RatchetRelay\Admin\TopicOptions::__construct(): Argument #8 ($extensions) must have at most 8 names
ValueError: RatchetRelay\Admin\TopicChange needs at least one setting to change
ValueError: RatchetRelay\Admin\TopicChange::__construct(): Argument #2 ($retention) must be a time or for ever: a topic that exists has no server default
ValueError: RatchetRelay\Admin\TopicChange::__construct(): Argument #3 ($maxMessageBytes) must be from 1 to 4294967295
ValueError: RatchetRelay\Admin\TopicChange::__construct(): Argument #4 ($segmentBytes) must be 1 or more
ValueError: RatchetRelay\Admin\ExtensionChange needs at least one extension name
ValueError: RatchetRelay\Admin\ExtensionChange::__construct(): Argument #3 ($disable) names "a", which is also enabled
ArgumentCountError: RatchetRelay\Admin\TopicInfo::__construct() expects exactly 12 arguments, 1 given
TypeError: Cannot assign string to property RatchetRelay\Admin\ExtensionImpact::$enabledCount of type int
ValueError: RatchetRelay\Admin\AclChange::grant(): Argument #1 ($principal) must have 1 to 2048 bytes
ValueError: RatchetRelay\Admin\AclChange::grant(): Argument #2 ($topic) must have 1 to 256 bytes
ArgumentCountError: RatchetRelay\Admin\AclChange::grant() expects at least 3 arguments, 2 given
TypeError: RatchetRelay\Admin\AclChange::revoke(): Argument #3 must be of type RatchetRelay\Admin\AclAction, string given
ValueError: RatchetRelay\Admin\AclChange::removePrincipal(): Argument #1 ($principal) must have 1 to 2048 bytes
ValueError: RatchetRelay\Admin\AclChange has at most 64 rows
bool(true)
bool(false)
array(1) {
  [0]=>
  array(2) {
    [0]=>
    string(6) "orders"
    [1]=>
    string(2) "v1"
  }
}
bool(true)
bool(true)
