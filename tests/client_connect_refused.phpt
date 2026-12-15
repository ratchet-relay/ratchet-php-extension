--TEST--
Client: a connect refused by a node keeps its code; a pooled connection takes the new timeout
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip_nodes();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

use RatchetRelay\Client;
use RatchetRelay\Exception\ConnectionException;
use RatchetRelay\Exception\ServerException;

/* A fake node, with the certificate of the server: see refusing_node.inc. */
function fake_node(int $code, string $mode, &$pipes)
{
    $tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';
    $proc = proc_open(
        [PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key", (string) $code, $mode],
        [0 => ['pipe', 'r'], 1 => ['pipe', 'w']],
        $pipes,
    );

    return [$proc, '127.0.0.1:' . trim(fgets($pipes[1]))];
}

function client(array $nodes, bool $persistent = false, int $timeoutMs = 10000): Client
{
    return new Client(
        nodes: $nodes,
        tls: ratchet_test_tls(),
        serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
        timeoutMs: $timeoutMs,
        persistent: $persistent,
    );
}

function idle(): string
{
    ob_start();
    (new ReflectionExtension('ratchet'))->info();
    preg_match('/Idle persistent connections => (\d+)/', ob_get_clean(), $m);
    return $m[1];
}

$topic = getenv('RATCHET_TEST_TOPIC');

foreach ([43 => 'stopping', 26 => 'not accepting'] as $code => $label) {
    [$proc, $node] = fake_node($code, 'hello', $pipes);

    echo "$label, alone\n";
    try {
        client([$node]);
        echo "no exception\n";
    } catch (ServerException $e) {
        printf("%s (%d), retryable %s\n", $e->errorCode()->name, $e->rawCode(),
            var_export($e->isRetryable(), true));
    }

    // The connect passes over the node that refused and takes the next one.
    echo "$label, then the server\n";
    var_dump(client([$node, getenv('RATCHET_TEST_NODE')])->send($topic, ratchet_test_message('a')));

    fclose($pipes[0]);
    proc_close($proc);
}

// A connection to a node that never answers a request goes to the pool with a 10 s timeout. The
// next client takes it with 300 ms, and its send times out after that.
echo "pooled connection, new timeout\n";
[$proc, $node] = fake_node(0, 'silent', $pipes);
client([$node], persistent: true)->close();
echo idle(), "\n";
$client = client([$node], persistent: true, timeoutMs: 300);
echo idle(), "\n";
$started = hrtime(true);
try {
    $client->send($topic, ratchet_test_message('b'));
    echo "no exception\n";
} catch (ConnectionException $e) {
    var_dump((hrtime(true) - $started) / 1e6 < 3000);
}
$client->close();

fclose($pipes[0]);
proc_close($proc);
?>
--EXPECT--
stopping, alone
Stopping (43), retryable true
stopping, then the server
enum(RatchetRelay\Messaging\PublishResult::Published)
not accepting, alone
NotAccepting (26), retryable true
not accepting, then the server
enum(RatchetRelay\Messaging\PublishResult::Published)
pooled connection, new timeout
1
0
bool(true)
