--TEST--
Cluster: found a cluster, then add, promote and remove nodes and move a leader
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip_nodes();
?>
--FILE--
<?php
use RatchetRelay\{Client, NodeAddress};
use RatchetRelay\Admin\{AclAction, AclChange};
use RatchetRelay\Cluster\{ClusterFounder, ClusterSettings, HealthState, NodeInfo, WaitFor};
use RatchetRelay\Exception\{NodeHoldsMemberListException, ServerException};
use RatchetRelay\Messaging\PublishResult;

require __DIR__ . '/server.inc';

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->errorCode()->name, "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', preg_replace('/127\.0\.0\.1:\d+/', 'NODE', $e->getMessage()), "\n";
    }
}

/* Read a value until it is as wanted. */
function until(callable $read, callable $wanted): mixed
{
    for ($i = 0; ; $i++) {
        $value = ratchet_test_retryable($read);

        if ($wanted($value) || $i === 200) {
            return $value;
        }

        usleep(50000);
    }
}

function addresses(array $nodes): array
{
    $out = array_map(fn(NodeInfo $n) => (string) $n->address(), $nodes);
    sort($out);

    return $out;
}

/* Five servers that wait to be founded. Three found the cluster, two are added later. */
$addrs = ratchet_test_nodes('cluster-found', 5);
$first = array_slice($addrs, 0, 3);
sort($first);
$tls = ratchet_test_tls();
$id = getenv('RATCHET_TEST_SERVER_ID');

/* A client of a server that waits to be founded. */
attempt(fn() => (new Client([$addrs[0]], $tls, $id, persistent: false))->cluster()->nodes()->list());

$founder = new ClusterFounder($first, $tls, $id, settings: new ClusterSettings(minVoters: 2, maxGroups: 8));
$members = $founder->found();
var_dump(addresses($members) === $first);
var_dump(array_unique(array_map(fn($n) => $n->isVoting(), $members)), count(array_filter($members, fn($n) => $n->isAnsweringNode())));
var_dump(array_unique(array_map(fn($n) => $n->health()->state()->name, $members)));

/* The servers are members now. */
attempt(fn() => $founder->found());

$client = new Client($first, $tls, $id, persistent: false);
$cluster = $client->cluster();
var_dump(addresses($cluster->nodes()->list()) === $first, $cluster->health()->worstState());
var_dump(array_map(fn($a) => $cluster->nodes()->health(NodeAddress::parse($a))->state()->name, $first));
$settings = $cluster->settings()->get();
var_dump($settings->minVoters(), $settings->maxGroups(), $settings->maxFrameBytes() === ClusterSettings::defaults()->maxFrameBytes());

/* The default group opens a moment after the founding, like the other data groups. */
[$cgroup, $default] = until(fn() => $cluster->groups()->list(), fn($g) => $g[1]->leader() !== null);
var_dump($cgroup->name(), $cgroup->isClusterGroup(), count($cgroup->voters()), $cgroup->learners(), $cgroup->leader() !== null, $cgroup->isDegraded());
var_dump($default->name(), $default->isDefaultGroup(), count($default->members()), in_array((string) $default->leader()->address(), $first, true));

/* The cluster takes rules, topics and messages. */
$acls = $client->admin()->acls();
ratchet_test_retryable(fn() => $acls->change((new AclChange($acls->list()))->grant(getenv('RATCHET_TEST_CLIENT_ID'), 'php-*', AclAction::Publish, AclAction::Consume)));
$topic = ratchet_test_retryable(fn() => $client->admin()->topics()->create('php-cluster'));
var_dump($topic->group(), ratchet_test_retryable(fn() => $client->send('php-cluster', ratchet_test_message('on a cluster'))) === PublishResult::Published);

/* Settings. */
var_dump(ratchet_test_retryable(fn() => $cluster->settings()->setMaxGroups(9))->isRestartRequired(), $cluster->settings()->get()->maxGroups());
var_dump(ratchet_test_retryable(fn() => $cluster->settings()->setMaxFrameBytes(1 << 20))->isRestartRequired(), $cluster->settings()->get()->maxFrameBytes());
attempt(fn() => $cluster->settings()->setMinVoters(5));

/* A fourth node, with a vote. */
$fourth = NodeAddress::parse($addrs[3]);
$added = ratchet_test_retryable(fn() => $cluster->nodes()->add($fourth, WaitFor::Voter));
var_dump((string) $added->address() === $addrs[3], $added->isVoting(), $added->isReadOnly(), $added->id() !== 0);
var_dump(count($cluster->nodes()->list()));
attempt(fn() => $cluster->nodes()->add($fourth));

/* A fifth node without a vote, promoted once it has caught up. */
$fifth = NodeAddress::parse($addrs[4]);
$added = ratchet_test_retryable(fn() => $cluster->nodes()->addReadOnly($fifth));
var_dump((string) $added->address() === $addrs[4], $added->isVoting(), $added->isReadOnly());
/* The data groups take a new member a moment after the node list shows it. */
$default = until(fn() => $cluster->groups()->list()[1], fn($g) => count($g->voters()) === 4 && count($g->learners()) === 1);
var_dump(count($default->voters()), addresses($default->learners()) === [$addrs[4]]);
$promoted = ratchet_test_retryable(fn() => $cluster->nodes()->promote($fifth));
var_dump($promoted->isVoting(), $promoted->isReadOnly());
var_dump(ratchet_test_retryable(fn() => $cluster->nodes()->promote($fifth))->isVoting());
var_dump(count(array_filter($cluster->nodes()->list(), fn($n) => $n->isVoting())));

/* Move the leader of the default group to a named voter, then let the leader pick. */
$default = until(fn() => $cluster->groups()->list()[1], fn($g) => count($g->voters()) === 5 && $g->leader() !== null);
$other = array_values(array_filter($default->voters(), fn($n) => $n->id() !== $default->leader()->id() && in_array((string) $n->address(), $first, true)))[0];
$leader = ratchet_test_retryable(fn() => $cluster->groups()->transferLeader('default', $other->address()));
var_dump($leader->id() === $other->id(), $leader->isVoting());
var_dump(ratchet_test_retryable(fn() => $cluster->groups()->transferLeader('default', $other->address()))->id() === $other->id());
$picked = ratchet_test_retryable(fn() => $cluster->groups()->transferLeader('default'));
var_dump($picked->id() !== $other->id());
attempt(fn() => $cluster->groups()->transferLeader('php-no-such-group'));
attempt(fn() => $cluster->groups()->transferLeader('default', new NodeAddress('127.0.0.1', 9)));

/* A leader cannot be removed. A node that leads nothing can. */
$groups = ratchet_test_retryable(fn() => $cluster->groups()->list());
attempt(fn() => $cluster->nodes()->remove($groups[0]->leader()->address()));
$leaders = array_map(fn($g) => $g->leader()?->id(), $groups);
$victim = array_values(array_filter($cluster->nodes()->list(), fn($n) => !in_array($n->id(), $leaders, true)))[0];
var_dump(ratchet_test_retryable(fn() => $cluster->nodes()->remove($victim->address())));
var_dump(count($cluster->nodes()->list()), in_array((string) $victim->address(), addresses($cluster->nodes()->list()), true));
attempt(fn() => $cluster->nodes()->remove($victim->address()));

/* The removed server keeps its member list: it cannot be added again as it is. */
try {
    ratchet_test_retryable(fn() => $cluster->nodes()->add($victim->address()));
    echo "no error\n";
} catch (NodeHoldsMemberListException $e) {
    var_dump((string) $e->node() === (string) $victim->address(), $e->isRetryable());
}

/* The message is still there after all of it. */
var_dump(ratchet_test_retryable(fn() => $client->admin()->topics()->sample('php-cluster'))?->value());
?>
--CLEAN--
<?php
require __DIR__ . '/server.inc';
ratchet_test_nodes_stop('cluster-found');
?>
--EXPECT--
RatchetRelay\Exception\ServerException: Forming
bool(true)
array(1) {
  [0]=>
  bool(true)
}
int(1)
array(1) {
  [0]=>
  string(2) "Ok"
}
RatchetRelay\Exception\ServerException: NotForming
bool(true)
enum(RatchetRelay\Cluster\HealthState::Ok)
array(3) {
  [0]=>
  string(2) "Ok"
  [1]=>
  string(2) "Ok"
  [2]=>
  string(2) "Ok"
}
int(2)
int(8)
bool(true)
string(7) "cluster"
bool(true)
int(3)
array(0) {
}
bool(true)
bool(false)
string(7) "default"
bool(true)
int(3)
bool(true)
string(7) "default"
bool(true)
bool(false)
int(9)
bool(true)
int(1048576)
RatchetRelay\Exception\ServerException: MinVotersAbove
bool(true)
bool(true)
bool(false)
bool(true)
int(4)
RatchetRelay\Exception\ServerException: MemberExists
bool(true)
bool(false)
bool(true)
int(4)
bool(true)
bool(true)
bool(false)
bool(true)
int(5)
bool(true)
bool(true)
bool(true)
bool(true)
RatchetRelay\Exception\ServerException: NotFound
RatchetRelay\Exception\ServerException: NotMember
RatchetRelay\Exception\ServerException: MemberIsLeader
NULL
int(4)
bool(false)
RatchetRelay\Exception\ServerException: NotMember
bool(true)
bool(false)
string(12) "on a cluster"
