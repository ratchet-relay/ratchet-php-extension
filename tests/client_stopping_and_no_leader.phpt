--TEST--
A node that answers STOPPING: the next request goes to another node. NO_LEADER is answered once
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

/* A fake node that refuses every request with one code, with the certificate of the server. */
function refusing_node(int $code, &$pipes)
{
    $tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';

    return proc_open(
        [PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key", (string) $code],
        [0 => ['pipe', 'r'], 1 => ['pipe', 'w']],
        $pipes,
    );
}

function client(string $first, bool $persistent): Client
{
    // The fake node first: every new connection goes to it.
    return new Client(
        nodes: [$first, getenv('RATCHET_TEST_NODE')],
        tls: ratchet_test_tls(),
        serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
        persistent: $persistent,
    );
}

function refused(string $label, callable $call): void
{
    try {
        $call();
        echo "$label: no exception\n";
    } catch (ServerException $e) {
        printf("%s: %s (%d), retryable %s\n", $label, $e->errorCode()->name, $e->rawCode(),
            var_export($e->isRetryable(), true));
    }
}

$topic = getenv('RATCHET_TEST_TOPIC');

$stopping = refusing_node(43, $pipes);
$node = '127.0.0.1:' . trim(fgets($pipes[1]));

echo "send\n";
$client = client($node, false);
refused('first', fn() => $client->send($topic, ratchet_test_message('a')));
var_dump($client->send($topic, ratchet_test_message('a')));
$client->close();

// Unlike BUSY, STOPPING moves every request on, not only one for a topic.
echo "other requests\n";
$client = client($node, false);
refused('first', fn() => $client->admin()->topics()->list());
var_dump(count($client->admin()->topics()->list()) > 0);
$client->close();

// An idle connection to the stopping node waits in the pool: the request after STOPPING skips it.
echo "persistent\n";
$first = client($node, true);
$first->close();
$client = client($node, true);
refused('first', fn() => $client->send($topic, ratchet_test_message('b')));
var_dump($client->send($topic, ratchet_test_message('b')));
$client->close();

fclose($pipes[0]);
proc_close($stopping);

// NO_LEADER comes back at once, and the client stays on its node: the caller owns the retry.
$noLeader = refusing_node(4, $pipes);
$node = '127.0.0.1:' . trim(fgets($pipes[1]));

echo "no leader\n";
$client = client($node, false);
$started = hrtime(true);
refused('first', fn() => $client->send($topic, ratchet_test_message('c')));
var_dump((hrtime(true) - $started) / 1e6 < 500);
refused('second', fn() => $client->send($topic, ratchet_test_message('c')));
$client->close();

fclose($pipes[0]);
proc_close($noLeader);
?>
--EXPECT--
send
first: Stopping (43), retryable true
enum(RatchetRelay\Messaging\PublishResult::Published)
other requests
first: Stopping (43), retryable true
bool(true)
persistent
first: Stopping (43), retryable true
enum(RatchetRelay\Messaging\PublishResult::Published)
no leader
first: NoLeader (4), retryable true
bool(true)
second: NoLeader (4), retryable true
