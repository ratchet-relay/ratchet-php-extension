--TEST--
Subscriptions: after librr_client reconnects a consumer by itself, a seek waits for it to become the active one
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

/*
 * The node takes the first seek and closes the connection, then refuses the second seek with
 * BAD_REQUEST (1), as a server does before it has made a new consumer the active one.
 */
$tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';
$proc = proc_open(
    [PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key", '1', 'reseek'],
    [0 => ['pipe', 'r'], 1 => ['pipe', 'w']],
    $pipes,
);
$client = new Client(
    nodes: ['127.0.0.1:' . trim(fgets($pipes[1]))],
    tls: ratchet_test_tls(),
    serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
    persistent: false,
);

function seek($sub): void
{
    try {
        $sub->seek(SeekPosition::earliest());
        echo "seek: moved\n";
    } catch (ServerException $e) {
        echo 'seek: ', $e->errorCode()->name, "\n";
    }
}

$sub = $client->subscribe('reseek-topic', 'reseek');
echo trim(fgets($pipes[1])), "\n";
// The seek makes the consumer the active one; then the node closes the connection.
seek($sub);
echo trim(fgets($pipes[1])), "\n";
// take() finds the connection closed, and librr_client subscribes again inside the call.
var_dump($sub->take(1000));
echo trim(fgets($pipes[1])), "\n";
// The new consumer is not the active one yet: the seek is tried again while it settles.
seek($sub);
echo trim(fgets($pipes[1])), ' ', trim(fgets($pipes[1])), "\n";

$sub->close();
$client->close();
fclose($pipes[0]);
proc_close($proc);
?>
--EXPECT--
subscribed
seek: moved
moved, dropped
NULL
subscribed
seek: moved
refused moved
