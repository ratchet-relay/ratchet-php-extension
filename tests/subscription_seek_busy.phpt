--TEST--
Subscriptions: a seek that the node answers with Busy is tried again within the timeout of the client
--EXTENSIONS--
ratchet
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
use RatchetRelay\Messaging\SeekPosition;

/* A node that opens any subscription and answers its first $refusals seeks with BUSY (6). */
function node(int $refusals): array
{
    $tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';
    $args = [PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key",
        '6', 'seek', (string) $refusals];
    $proc = proc_open($args, [0 => ['pipe', 'r'], 1 => ['pipe', 'w']], $pipes);

    return [$proc, $pipes, '127.0.0.1:' . trim(fgets($pipes[1]))];
}

function client(string $node, int $timeoutMs): Client
{
    return new Client(
        nodes: [$node],
        tls: ratchet_test_tls(),
        serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
        timeoutMs: $timeoutMs,
        persistent: false,
    );
}

/* What the node answered to each seek, as it printed it. */
function answers($out, int $count): string
{
    $lines = [];

    for ($i = 0; $i < $count; $i++) {
        $lines[] = trim(fgets($out));
    }

    return implode(' ', $lines);
}

function seek($sub): void
{
    $start = hrtime(true);

    try {
        $sub->seek(SeekPosition::earliest());
        echo "moved\n";
    } catch (ServerException $e) {
        printf("%s, retryable %s, after the timeout %s\n", $e->errorCode()->name,
            var_export($e->isRetryable(), true),
            var_export((hrtime(true) - $start) / 1e6 >= 400, true));
    }
}

echo "busy three times, then taken\n";
[$proc, $pipes, $node] = node(3);
$client = client($node, 5000);
$sub = $client->subscribe('busy-topic', 'busy');
seek($sub);
echo answers($pipes[1], 4), "\n";
seek($sub);
echo answers($pipes[1], 1), "\n";
$sub->close();
$client->close();
fclose($pipes[0]);
proc_close($proc);

echo "busy for the whole timeout\n";
[$proc, $pipes, $node] = node(-1);
$client = client($node, 400);
$sub = $client->subscribe('busy-topic', 'busy');
seek($sub);
// A refusal keeps the subscription: the next seek is refused again, it does not find it ended.
seek($sub);
$sub->close();
$client->close();
fclose($pipes[0]);
proc_close($proc);
?>
--EXPECT--
busy three times, then taken
moved
refused refused refused moved
moved
moved
busy for the whole timeout
Busy, retryable true, after the timeout true
Busy, retryable true, after the timeout true
