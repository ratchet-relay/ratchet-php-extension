--TEST--
Cluster: nodes, health, data groups and settings of a standalone server
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
use RatchetRelay\NodeAddress;
use RatchetRelay\Cluster\{ClusterSettings, HealthState};
use RatchetRelay\Exception\ServerException;

require __DIR__ . '/server.inc';

function attempt(callable $f): void
{
    try {
        ratchet_test_busy($f);
        echo "no error\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', preg_replace('/127\.0\.0\.1:\d+/', 'NODE', $e->getMessage()), ' ', $e->errorCode->name, "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', preg_replace('/127\.0\.0\.1:\d+/', 'NODE', $e->getMessage()), "\n";
    }
}

$client = ratchet_test_client(persistent: false);
$cluster = $client->cluster();
$self = getenv('RATCHET_TEST_NODE');

$nodes = $cluster->nodes()->list();
var_dump(count($nodes));
$node = $nodes[0];
var_dump($node->id !== 0, (string) $node->address === $self, $node->voting, $node->readOnly, $node->answeringNode);
var_dump($node->health->state, $node->health->reasons, $node->health->unknownReasonBits, $node->healthReportAgeMs);

$health = $cluster->nodes()->health();
var_dump($health->state, $health->reasons, $health->unknownReasonBits);
var_dump($cluster->nodes()->health($node->address) == $health);
attempt(fn() => $cluster->nodes()->health(new NodeAddress('127.0.0.1', 1)));

$all = $cluster->health();
var_dump($all->worstState, $all->nodes == $nodes);

$groups = $cluster->groups()->list();
var_dump(array_map(fn($g) => $g->name, $groups));
[$first, $default] = $groups;
var_dump($first->clusterGroup, $first->defaultGroup, $first->topicCount, $first->hostedByAnsweringNode, $first->degraded, $first->leaderTransferRunning);
var_dump($default->clusterGroup, $default->defaultGroup, $default->topicCount > 0, $default->txlogBytes > 0, $default->zoneFilter, $default->tagFilters);
var_dump($default->leader == $node, $default->members == [$node], $default->voters == [$node], $default->learners);

$settings = $cluster->settings();
$now = $settings->get();
var_dump($now instanceof ClusterSettings, $now->maxFrameBytes >= 65536, $now->minVoters >= 2);

/* A change of a setting shows when the call returns. */
$groups_now = $now->maxGroups === 30 ? 31 : 30;
$result = ratchet_test_busy(fn() => $settings->setMaxGroups($groups_now));
var_dump($result->restartRequired, $settings->get()->maxGroups === $groups_now);
$appends = $now->maxInflightAppends === 8 ? 9 : 8;
var_dump(ratchet_test_busy(fn() => $settings->setMaxInflightAppends($appends))->restartRequired, $settings->get()->maxInflightAppends === $appends);

attempt(fn() => $settings->setMaxGroups(0));
attempt(fn() => $settings->setMaxFrameBytes(1));
attempt(fn() => $settings->setMinVoters(6));
attempt(fn() => $settings->setMaxInflightAppends(4, 0));

/* A standalone server has one voter: it cannot grow, and its leader has nowhere to go. */
attempt(fn() => $cluster->nodes()->add(new NodeAddress('127.0.0.1', 9)));
attempt(fn() => $cluster->nodes()->addReadOnly(new NodeAddress('127.0.0.1', 9), 0));
attempt(fn() => $cluster->nodes()->promote(new NodeAddress('rr9.example.org', 9), 1000));
attempt(fn() => $cluster->nodes()->remove(new NodeAddress('rr9.example.org', 9), 1000));
attempt(fn() => $cluster->nodes()->remove($node->address, 1000));
attempt(fn() => $cluster->groups()->transferLeader('default', timeoutMs: 1000));
attempt(fn() => $cluster->groups()->transferLeader('php-no-such-group'));
attempt(fn() => $cluster->groups()->transferLeader(''));
attempt(fn() => $cluster->groups()->transferLeader('default', null, 0));

/* The shortcuts. */
var_dump($cluster->listNodes() == $nodes, $cluster->nodeHealth($node->address) == $health);
var_dump($cluster->listGroups() == $cluster->groups()->list(), $cluster->getSettings() == $settings->get());
attempt(fn() => $cluster->nodeHealth());

$client->close();
attempt(fn() => $cluster->nodes()->list());
attempt(fn() => $client->cluster());
?>
--EXPECT--
int(1)
bool(true)
bool(true)
bool(true)
bool(false)
bool(true)
enum(RatchetRelay\Cluster\HealthState::Ok)
array(0) {
}
int(0)
int(0)
enum(RatchetRelay\Cluster\HealthState::Ok)
array(0) {
}
int(0)
bool(true)
RatchetRelay\Exception\ConnectionException: read the health of node NODE: connection failed or closed
enum(RatchetRelay\Cluster\HealthState::Ok)
bool(true)
array(2) {
  [0]=>
  string(7) "cluster"
  [1]=>
  string(7) "default"
}
bool(true)
bool(false)
int(0)
bool(true)
bool(false)
bool(false)
bool(false)
bool(true)
bool(true)
bool(true)
NULL
array(0) {
}
bool(true)
bool(true)
bool(true)
array(0) {
}
bool(true)
bool(true)
bool(true)
bool(false)
bool(true)
bool(false)
bool(true)
ValueError: RatchetRelay\Cluster\Settings::setMaxGroups(): Argument #1 ($groups) must be from 1 to 256
ValueError: RatchetRelay\Cluster\Settings::setMaxFrameBytes(): Argument #1 ($bytes) must be from 65536 to 8388608
ValueError: RatchetRelay\Cluster\Settings::setMinVoters(): Argument #1 ($voters) must be from 2 to 5
ValueError: RatchetRelay\Cluster\Settings::setMaxInflightAppends(): Argument #2 ($timeoutMs) must be from 1 to 4294967295
LogicException: add node NODE: the cluster has 1 voters and needs 2 or more to take a node (a standalone server cannot grow): nothing was changed
ValueError: RatchetRelay\Cluster\Nodes::addReadOnly(): Argument #2 ($timeoutMs) must be from 1 to 4294967295
RatchetRelay\Exception\ServerException: promote node rr9.example.org:9: the node is not a member (code 28) NotMember
RatchetRelay\Exception\ServerException: remove node rr9.example.org:9: the node is not a member (code 28) NotMember
RatchetRelay\Exception\ServerException: remove node NODE: the removal would leave fewer voters than min_voters (code 36) MinVotersFloor
RatchetRelay\Exception\ServerException: transfer the leader of group default: no other voter of the group is healthy and caught up (code 41) NoCandidate
RatchetRelay\Exception\ServerException: transfer the leader of group php-no-such-group: not found (code 9) NotFound
ValueError: RatchetRelay\Cluster\DataGroups::transferLeader(): Argument #1 ($group) must have 1 to 255 bytes
ValueError: RatchetRelay\Cluster\DataGroups::transferLeader(): Argument #3 ($timeoutMs) must be from 1 to 4294967295
bool(true)
bool(true)
bool(true)
bool(true)
ArgumentCountError: RatchetRelay\Cluster\Cluster::nodeHealth() expects exactly 1 argument, 0 given
Error: RatchetRelay\Client is closed
Error: RatchetRelay\Client is closed
