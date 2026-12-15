--TEST--
Cluster: the value classes, the founder's arguments, and a fake of the interfaces without a server
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\{NodeAddress, TlsConfig};
use RatchetRelay\Cluster\{ClusterFounder, ClusterHealth, ClusterInterface, ClusterSettings, DataGroupInfo, DataGroupsInterface, HealthReason, HealthState, NodeHealth, NodeInfo, NodesInterface, SettingResult, SettingsInterface, WaitFor};
use RatchetRelay\Exception\{ChangePendingException, FoundingIncompleteException, LeaderTransferFailedException, NodeHoldsMemberListException, RatchetException};

$d = ClusterSettings::defaults();
var_dump($d->maxFrameBytes(), $d->maxInflightAppends(), $d->minVoters(), $d->maxGroups());
var_dump(new ClusterSettings() == $d);
$s = new ClusterSettings(maxFrameBytes: 65536, maxInflightAppends: 1024, minVoters: 5, maxGroups: 1);
var_dump($s->maxFrameBytes(), $s->maxInflightAppends(), $s->minVoters(), $s->maxGroups());
var_dump((new ClusterSettings(minVoters: 2))->maxGroups() === $d->maxGroups());

/* Every result value can be made by hand. */
$ok = new NodeHealth(HealthState::Ok, [], 0);
$bad = new NodeHealth(HealthState::Degraded, [HealthReason::ExtensionMissing, HealthReason::ApplyStopped, HealthReason::GroupNotOpen, HealthReason::ClusterHeldOut, HealthReason::LogFull], 32);
var_dump($bad->state(), $bad->reasons(), $bad->unknownReasonBits());
$a = new NodeInfo(11, new NodeAddress('rr1.example.org', 7443), true, false, true, $ok, 0);
$b = new NodeInfo(12, NodeAddress::parse('[::1]:7443'), false, true, false, $bad, null);
var_dump($a->id(), (string) $a->address(), $a->isVoting(), $a->isReadOnly(), $a->isAnsweringNode(), $a->health() === $ok, $a->healthReportAgeMs());
var_dump((string) $b->address(), $b->healthReportAgeMs());
var_dump($a->isGroupNotOpen(), (new NodeInfo(14, new NodeAddress('rr4.example.org', 7443), true, false, false, $bad, 0, true))->isGroupNotOpen());
$health = new ClusterHealth(HealthState::Degraded, [$a, $b]);
var_dump($health->worstState(), count($health->nodes()));
$group = new DataGroupInfo('default', $a, [$a, $b], [$a], [$b], 3, 1024, null, ['fast'], false, true, false, true, false);
var_dump($group->name(), $group->leader() === $a, count($group->members()), count($group->voters()), count($group->learners()));
var_dump($group->topicCount(), $group->txlogBytes(), $group->zoneFilter(), $group->tagFilters());
var_dump($group->isClusterGroup(), $group->isDefaultGroup(), $group->isDegraded(), $group->isHostedByAnsweringNode(), $group->isLeaderTransferRunning());
var_dump((new SettingResult(true))->isRestartRequired());
var_dump(array_map(fn($c) => $c->name, WaitFor::cases()), array_map(fn($c) => $c->name, HealthState::cases()));

/* The exceptions. */
$e = new FoundingIncompleteException('two saved', [$a->address()]);
var_dump($e instanceof RatchetException, $e->getMessage(), (string) $e->committedNodes()[0], $e->isRetryable());
$e = new LeaderTransferFailedException('lost', 'default', $b);
var_dump($e->group(), $e->leader() === $b, $e->isRetryable(), (new LeaderTransferFailedException('lost', 'default', null))->leader());
$e = new NodeHoldsMemberListException('holds', $b->address());
var_dump((string) $e->node(), $e->isRetryable());
var_dump((new ChangePendingException('late'))->isRetryable());

$tls = new TlsConfig('client.pem', 'client.key', 'ca.pem');
$id = 'spiffe://example.org/node/*';
$three = ['a:1', 'b:2', new NodeAddress('c', 3)];
$five = [...$three, 'd:4', 'e:5'];
new ClusterFounder($three, $tls, $id);
new ClusterFounder($five, $tls, $id, voters: 5, settings: new ClusterSettings(minVoters: 5), timeoutMs: 500);
echo "founders made\n";

$bad = [
    fn() => new ClusterSettings(maxFrameBytes: 65535),
    fn() => new ClusterSettings(maxInflightAppends: 1025),
    fn() => new ClusterSettings(minVoters: 1),
    fn() => new ClusterSettings(maxGroups: 257),
    fn() => new NodeInfo(1),
    fn() => new NodeHealth('Ok', [], 0),
    fn() => new ClusterFounder(['a:1', 'b:2'], $tls, $id),
    fn() => new ClusterFounder(array_map(fn($i) => "n$i:1", range(1, 17)), $tls, $id),
    fn() => new ClusterFounder(['a:1', 'b:2', 'a:1'], $tls, $id),
    fn() => new ClusterFounder(['a:1', 'b:2', 'c'], $tls, $id),
    fn() => new ClusterFounder(['a:1', 'b:2', 3], $tls, $id),
    fn() => new ClusterFounder($three, $tls, ''),
    fn() => new ClusterFounder($three, $tls, '*'),
    fn() => new ClusterFounder($three, $tls, $id, voters: 4),
    fn() => new ClusterFounder($three, $tls, $id, voters: 5),
    fn() => new ClusterFounder($three, $tls, $id, settings: new ClusterSettings(minVoters: 4)),
    fn() => new ClusterFounder($three, $tls, $id, timeoutMs: 0),
    fn() => (new ClusterFounder($three, $tls, $id))->found(0),
    fn() => (new ClusterFounder(['127.0.0.1:1', '127.0.0.1:2', '127.0.0.1:3'], $tls, $id, timeoutMs: 200))->found(),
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
final class FakeNodes implements NodesInterface
{
    public function __construct(private array $nodes) {}
    public function list(): array { return $this->nodes; }
    public function health(?NodeAddress $node = null): NodeHealth { return $this->nodes[0]->health(); }
    public function add(NodeAddress $node, WaitFor $waitFor = WaitFor::Member, int $timeoutMs = 60000): NodeInfo { throw new LogicException('not faked'); }
    public function addReadOnly(NodeAddress $node, int $timeoutMs = 60000): NodeInfo { throw new LogicException('not faked'); }
    public function promote(NodeAddress $node, int $timeoutMs = 60000): NodeInfo { throw new LogicException('not faked'); }
    public function remove(NodeAddress $node, int $timeoutMs = 60000): void { throw new LogicException('not faked'); }
}

final class FakeCluster implements ClusterInterface
{
    public function __construct(private NodesInterface $nodes, private ClusterHealth $health) {}
    public function nodes(): NodesInterface { return $this->nodes; }
    public function groups(): DataGroupsInterface { throw new LogicException('not faked'); }
    public function settings(): SettingsInterface { throw new LogicException('not faked'); }
    public function health(): ClusterHealth { return $this->health; }
}

function voters_that_are_not_ok(ClusterInterface $cluster): array
{
    return array_map(
        fn(NodeInfo $n) => (string) $n->address(),
        array_filter($cluster->nodes()->list(), fn(NodeInfo $n) => $n->isVoting() && $n->health()->state() !== HealthState::Ok),
    );
}

$c = new NodeInfo(13, new NodeAddress('rr3.example.org', 7443), true, false, false, $bad_health = new NodeHealth(HealthState::Unhealthy, [], 0), 900);
$fake = new FakeCluster(new FakeNodes([$a, $b, $c]), new ClusterHealth(HealthState::Unhealthy, [$a, $b, $c]));
var_dump(voters_that_are_not_ok($fake), $fake->health()->worstState());
var_dump(is_subclass_of(RatchetRelay\Cluster\Cluster::class, ClusterInterface::class), is_subclass_of(RatchetRelay\Cluster\Nodes::class, NodesInterface::class));
var_dump((new ReflectionMethod(RatchetRelay\ClientInterface::class, 'cluster'))->getReturnType()->getName());
?>
--EXPECT--
int(262144)
int(4)
int(3)
int(16)
bool(true)
int(65536)
int(1024)
int(5)
int(1)
bool(true)
enum(RatchetRelay\Cluster\HealthState::Degraded)
array(5) {
  [0]=>
  enum(RatchetRelay\Cluster\HealthReason::ExtensionMissing)
  [1]=>
  enum(RatchetRelay\Cluster\HealthReason::ApplyStopped)
  [2]=>
  enum(RatchetRelay\Cluster\HealthReason::GroupNotOpen)
  [3]=>
  enum(RatchetRelay\Cluster\HealthReason::ClusterHeldOut)
  [4]=>
  enum(RatchetRelay\Cluster\HealthReason::LogFull)
}
int(32)
int(11)
string(20) "rr1.example.org:7443"
bool(true)
bool(false)
bool(true)
bool(true)
int(0)
string(10) "[::1]:7443"
NULL
bool(false)
bool(true)
enum(RatchetRelay\Cluster\HealthState::Degraded)
int(2)
string(7) "default"
bool(true)
int(2)
int(1)
int(1)
int(3)
int(1024)
NULL
array(1) {
  [0]=>
  string(4) "fast"
}
bool(false)
bool(true)
bool(false)
bool(true)
bool(false)
bool(true)
array(2) {
  [0]=>
  string(6) "Member"
  [1]=>
  string(5) "Voter"
}
array(4) {
  [0]=>
  string(2) "Ok"
  [1]=>
  string(8) "Degraded"
  [2]=>
  string(9) "Unhealthy"
  [3]=>
  string(7) "Unknown"
}
bool(true)
string(9) "two saved"
string(20) "rr1.example.org:7443"
bool(false)
string(7) "default"
bool(true)
bool(true)
NULL
string(10) "[::1]:7443"
bool(false)
bool(false)
founders made
ValueError: RatchetRelay\Cluster\ClusterSettings::__construct(): Argument #1 ($maxFrameBytes) must be from 65536 to 8388608
ValueError: RatchetRelay\Cluster\ClusterSettings::__construct(): Argument #2 ($maxInflightAppends) must be from 1 to 1024
ValueError: RatchetRelay\Cluster\ClusterSettings::__construct(): Argument #3 ($minVoters) must be from 2 to 5
ValueError: RatchetRelay\Cluster\ClusterSettings::__construct(): Argument #4 ($maxGroups) must be from 1 to 256
ArgumentCountError: RatchetRelay\Cluster\NodeInfo::__construct() expects at least 7 arguments, 1 given
TypeError: Cannot assign string to property RatchetRelay\Cluster\NodeHealth::$state of type RatchetRelay\Cluster\HealthState
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #1 ($nodes) must have 3 to 16 nodes
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #1 ($nodes) must have 3 to 16 nodes
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #1 ($nodes) names a:1 twice
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #1 ($nodes) must be "host:port"
TypeError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #1 ($nodes) must hold only strings and RatchetRelay\NodeAddress objects, int found
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #3 ($serverIdentity) must not be empty
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #3 ($serverIdentity) must be a SPIFFE ID, or a prefix of one that ends in its only "*"
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #4 ($voters) must be 3 or 5, and at most the number of nodes
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #4 ($voters) must be 3 or 5, and at most the number of nodes
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #5 ($settings) must not have minVoters (4) above the voters (3)
ValueError: RatchetRelay\Cluster\ClusterFounder::__construct(): Argument #6 ($timeoutMs) must be from 1 to 4294967295
ValueError: RatchetRelay\Cluster\ClusterFounder::found(): Argument #1 ($waitMs) must be from 1 to 4294967295
RatchetRelay\Exception\ConnectionException: connect to 127.0.0.1:1: no node was changed: connection failed or closed
array(1) {
  [2]=>
  string(20) "rr3.example.org:7443"
}
enum(RatchetRelay\Cluster\HealthState::Unhealthy)
bool(true)
bool(true)
string(37) "RatchetRelay\Cluster\ClusterInterface"
