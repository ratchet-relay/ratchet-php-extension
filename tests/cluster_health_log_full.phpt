--TEST--
Cluster: a node that reports a full log disk shows the reason LogFull; a newer bit stays unknown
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

/* A node that answers HEALTH with the state Degraded and these reason bits. */
function health(int $reasons): void
{
    $tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';
    $node = proc_open(
        [PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key", '6',
            'health', (string) $reasons],
        [0 => ['pipe', 'r'], 1 => ['pipe', 'w']],
        $pipes,
    );
    $client = new Client(
        nodes: ['127.0.0.1:' . trim(fgets($pipes[1]))],
        tls: ratchet_test_tls(),
        serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
        persistent: false,
    );
    $health = $client->cluster()->nodes()->health();

    echo $health->state()->name, ': ', implode(' ', array_map(fn($r) => $r->name,
        $health->reasons())), ', unknown bits ', $health->unknownReasonBits(), "\n";
    $client->close();
    fclose($pipes[0]);
    proc_close($node);
}

health(16);
health(4 | 16);
health(16 | 32);
?>
--EXPECT--
Degraded: LogFull, unknown bits 0
Degraded: GroupNotOpen LogFull, unknown bits 0
Degraded: LogFull, unknown bits 32
