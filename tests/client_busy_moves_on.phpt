--TEST--
A node that answers BUSY to a request for a topic: the next request goes to another node
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip_nodes();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

use RatchetRelay\Client;
use RatchetRelay\Exception\ServerException;

/* The busy node presents the certificate of the standalone server. */
$tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';
$busy = proc_open(
    [PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key"],
    [0 => ['pipe', 'r'], 1 => ['pipe', 'w']],
    $pipes,
);
$busyNode = '127.0.0.1:' . trim(fgets($pipes[1]));
$topic = getenv('RATCHET_TEST_TOPIC');

function client(string $busyNode, bool $persistent): Client
{
    // The busy node first: every new connection goes to it.
    return new Client(
        nodes: [$busyNode, getenv('RATCHET_TEST_NODE')],
        tls: ratchet_test_tls(),
        serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
        persistent: $persistent,
    );
}

function busy(string $label, callable $call): void
{
    try {
        $call();
        echo "$label: no exception\n";
    } catch (ServerException $e) {
        printf("%s: %s, retryable %s\n", $label, $e->errorCode()->name,
            var_export($e->isRetryable(), true));
    }
}

echo "send\n";
$client = client($busyNode, false);
busy('first', fn() => $client->send($topic, ratchet_test_message('a')));
var_dump($client->send($topic, ratchet_test_message('a')));
$client->close();

echo "sample\n";
$client = client($busyNode, false);
busy('first', fn() => $client->admin()->topics()->sample($topic));
var_dump($client->admin()->topics()->sample($topic) !== null);
$client->close();

echo "preview of a delete\n";
$client = client($busyNode, false);
busy('first', fn() => $client->admin()->topics()->previewDelete($topic));
var_dump($client->admin()->topics()->previewDelete($topic)->topicId() > 0);
$client->close();

// Two idle connections to the busy node wait in the pool: the request after BUSY takes neither.
echo "persistent\n";
$first = client($busyNode, true);
$second = client($busyNode, true);
$first->close();
$second->close();
$client = client($busyNode, true);
busy('first', fn() => $client->send($topic, ratchet_test_message('b')));
var_dump($client->send($topic, ratchet_test_message('b')));
$client->close();

// Other requests stay on their node: a list of the topics is not one the group answers.
echo "other requests\n";
$client = client($busyNode, false);
busy('first', fn() => $client->admin()->topics()->list());
busy('second', fn() => $client->admin()->topics()->list());
$client->close();

fclose($pipes[0]);
proc_close($busy);
?>
--EXPECT--
send
first: Busy, retryable true
enum(RatchetRelay\Messaging\PublishResult::Published)
sample
first: Busy, retryable true
bool(true)
preview of a delete
first: Busy, retryable true
bool(true)
persistent
first: Busy, retryable true
enum(RatchetRelay\Messaging\PublishResult::Published)
other requests
first: Busy, retryable true
second: Busy, retryable true
