--TEST--
Subscriptions: take() and seek() open the subscription again after a lost connection, NoLeader, Busy and Stopping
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
use RatchetRelay\Exception\{ConnectionException, ServerException, SubscriptionEndedException};
use RatchetRelay\Messaging\{Batch, IncomingMessage, SeekPosition, StartPosition, SubscribeOptions};

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->errorCode()->name, ', retryable ', var_export($e->isRetryable(), true), "\n";
    } catch (Throwable $e) {
        echo get_class($e), ', retryable ', var_export($e->isRetryable(), true), "\n";
    }
}

function show(?Batch $batch): void
{
    echo $batch === null ? 'no batch' : implode(' ', array_map(fn(IncomingMessage $d) => $d->sequence() . '=' . $d->value(), $batch->messages())), "\n";
}

/* Run a call, and say whether it took about the time expected: not less, and not much more. */
function timed(int $ms, callable $f): mixed
{
    $started = hrtime(true);
    $result = $f();
    $took = (hrtime(true) - $started) / 1e6;
    echo $took >= $ms - 5 && $took < $ms + 750 ? "about $ms ms\n" : "$took ms, not about $ms ms\n";

    return $result;
}

$node = getenv('RATCHET_TEST_NODE');
$admin = ratchet_test_client(persistent: false);
$topic = ratchet_test_fresh_topic($admin, 'php-sub-reconnect');
ratchet_test_publish($admin, $topic, 'a', 'b', 'c');

// Every connection of the subscription goes through the relay. The timeout of the client bounds
// a subscribe or a seek that cannot open the subscription.
$relay = ratchet_test_relay($node);
$client = new Client(
    nodes: [$relay->address],
    tls: ratchet_test_tls(),
    serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
    timeoutMs: 1000,
    persistent: false,
);
// The start applies to the first open only: a reopen resumes, and so gets b and c again.
$sub = $client->subscribe($topic, 'reconnect', new SubscribeOptions(start: StartPosition::Latest));
show($sub->take(300));
$sub->seek(SeekPosition::earliest());
$batch = $sub->take(5000);
show($batch);
$batch->ackTo(1);
// The relay passes the ack on before it reads the cut.
usleep(100000);

echo "the connection drops: the messages after the ack come again\n";
$relay->command('cut');
$again = $sub->take(5000);
show($again);
// The ack of a batch from before the reconnect does nothing.
$batch->ack();
$relay->command('cut');
show($sub->take(5000));

echo "NoLeader while the subscription opens again: take() returns null at its timeout\n";
$noLeader = ratchet_test_refusing_node(4);
$relay->command("to $noLeader->address");
$relay->command('cut');
show(timed(500, fn() => $sub->take(500)));
show(timed(0, fn() => $sub->take(0)));

echo "Busy, and Stopping in the hello\n";
$busy = ratchet_test_refusing_node(6);
$relay->command("to $busy->address");
show($sub->take(300));
$stopping = ratchet_test_refusing_node(43, 'hello');
$relay->command("to $stopping->address");
show($sub->take(300));

echo "subscribe() and seek() try for the timeout of the client, then throw\n";
timed(1000, fn() => attempt(fn() => $client->subscribe($topic, 'reconnect-2')));
attempt(fn() => $sub->seek(SeekPosition::earliest()));

echo "no node answers: take() throws, and the next one tries again\n";
$relay->command('down');
timed(400, fn() => attempt(fn() => $sub->take(400)));

echo "the node is back\n";
$relay->command("to $node");
$relay->command('up');
ratchet_test_publish($admin, $topic, 'd');
$batch = $sub->take(5000);
show($batch);
$batch->ack();

echo "a seek opens the subscription again by itself\n";
$relay->command('cut');
$sub->seek(SeekPosition::sequence(3));
show($sub->take(5000));
$sub->close();

$relay->stop();
$noLeader->stop();
$busy->stop();
$stopping->stop();
ratchet_test_busy(fn() => $admin->admin()->topics()->delete($topic));
?>
--EXPECT--
no batch
1=a 2=b 3=c
the connection drops: the messages after the ack come again
2=b 3=c
2=b 3=c
NoLeader while the subscription opens again: take() returns null at its timeout
about 500 ms
no batch
about 0 ms
no batch
Busy, and Stopping in the hello
no batch
no batch
subscribe() and seek() try for the timeout of the client, then throw
RatchetRelay\Exception\ServerException: Stopping, retryable true
about 1000 ms
RatchetRelay\Exception\ServerException: Stopping, retryable true
no node answers: take() throws, and the next one tries again
RatchetRelay\Exception\ConnectionException, retryable true
about 400 ms
the node is back
2=b 3=c 4=d
a seek opens the subscription again by itself
3=c 4=d
