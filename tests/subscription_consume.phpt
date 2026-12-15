--TEST--
Subscriptions: take, the deliveries, ack and resume, ackTo, the take() timeout, and bad arguments
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

use RatchetRelay\Exception\{ServerException, SubscriptionEndedException};
use RatchetRelay\Messaging\{Batch, Delivery, MessageId, SubscribeOptions};

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->errorCode()->name, ', retryable ', var_export($e->isRetryable(), true), "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

/* The sequences and values of a batch. */
function show(?Batch $batch): void
{
    if ($batch === null) {
        echo "no batch\n";
        return;
    }

    echo implode(' ', array_map(fn(Delivery $d) => $d->sequence() . '=' . $d->value(), $batch->deliveries())), "\n";
}

$client = ratchet_test_client(persistent: false);
$topic = ratchet_test_fresh_topic($client, 'php-sub-consume');
$before = new DateTimeImmutable();
$ids = ratchet_test_publish($client, $topic, 'a', 'b', 'c', '', 'e');
$after = new DateTimeImmutable();

echo "take\n";
$sub = $client->subscribe($topic, 'consume', new SubscribeOptions(batchMaxMessages: 3));
var_dump($sub->topic(), $sub->name());
$batch = $sub->take(5000);
show($batch);

$d = $batch->deliveries()[0];
var_dump($d->messageId()->equals($ids[0]), $d->schemaVersion(), $d->isRedelivered(), $d->isTransactionStart(), $d->isTransactionEnd());
$time = $d->commitTime();
var_dump($time instanceof DateTimeImmutable, $time->getTimezone()->getName(), $time >= $before->modify('-1 second'), $time <= $after->modify('+1 second'));
// To the microsecond: the commit times of the messages differ.
var_dump($batch->deliveries()[1]->commitTime() > $time);

echo "the batch stays valid after the next take\n";
$next = $sub->take(5000);
show($next);
var_dump($next->deliveries()[0]->value() === '', $next->deliveries()[0]->messageId()->equals($ids[3]));
show($batch);

echo "ack, close, and resume after the ack\n";
$batch->ack();
$sub->close();
attempt(fn() => $sub->take(0));
attempt(fn() => $sub->seek(RatchetRelay\Messaging\SeekPosition::earliest()));
attempt(fn() => $next->ack());
$sub->close();

$sub = $client->subscribe($topic, 'consume');
$again = $sub->take(5000);
show($again);
var_dump($again->deliveries()[0]->isRedelivered());

echo "ackTo acks part of a batch\n";
attempt(fn() => $again->ackTo(3));
attempt(fn() => $again->ackTo(6));
$again->ackTo(4);
$sub->close();
$sub = $client->subscribe($topic, 'consume');
show($sub->take(5000));

echo "the take() timeout\n";
$started = hrtime(true);
show($sub->take(400));
$ms = (hrtime(true) - $started) / 1e6;
var_dump($ms >= 395 && $ms < 1500);
$started = hrtime(true);
show($sub->take(0));
var_dump((hrtime(true) - $started) / 1e6 < 300);

echo "a take with no timeout waits for the next message\n";
$client->send($topic, ratchet_test_message('f'));
show($sub->take());

echo "bad arguments\n";
attempt(fn() => $sub->take(-1));
attempt(fn() => $client->subscribe('', 'x'));
attempt(fn() => $client->subscribe($topic, ''));
attempt(fn() => $client->subscribe($topic, str_repeat('n', 128)));
attempt(fn() => $client->subscribe(str_repeat('t', 300), 'x'));
attempt(fn() => $client->subscribe("php\0sub", 'x'));
attempt(fn() => $client->subscribe('php-sub-no-such-topic', 'x'));
var_dump($client->subscribe($topic, str_repeat('n', 127))->name() === str_repeat('n', 127));
attempt(fn() => clone $sub);
attempt(fn() => serialize($sub));

echo "the subscription outlives its client\n";
$client->close();
attempt(fn() => $client->subscribe($topic, 'consume'));
show($sub->take(0));
$client = ratchet_test_client(persistent: false);
$client->send($topic, ratchet_test_message('g'));
show($sub->take(5000));
$sub->close();

ratchet_test_busy(fn() => $client->admin()->topics()->delete($topic));
?>
--EXPECT--
take
string(15) "php-sub-consume"
string(7) "consume"
1=a 2=b 3=c
bool(true)
int(0)
bool(false)
bool(true)
bool(true)
bool(true)
string(6) "+00:00"
bool(true)
bool(true)
bool(true)
the batch stays valid after the next take
4= 5=e
bool(true)
bool(true)
1=a 2=b 3=c
ack, close, and resume after the ack
RatchetRelay\Exception\SubscriptionEndedException: subscription consume of php-sub-consume: the subscription is closed
RatchetRelay\Exception\SubscriptionEndedException: subscription consume of php-sub-consume: the subscription is closed
no error
4= 5=e
bool(true)
ackTo acks part of a batch
ValueError: RatchetRelay\Messaging\Batch::ackTo(): Argument #1 ($sequence) must be from 4 to 5, the sequences of this batch
ValueError: RatchetRelay\Messaging\Batch::ackTo(): Argument #1 ($sequence) must be from 4 to 5, the sequences of this batch
5=e
the take() timeout
no batch
bool(true)
no batch
bool(true)
a take with no timeout waits for the next message
6=f
bad arguments
ValueError: RatchetRelay\Messaging\Subscription::take(): Argument #1 ($timeoutMs) must be 0 or more, or null
ValueError: RatchetRelay\Client::subscribe(): Argument #1 ($topic) must have 1 to 255 bytes
ValueError: RatchetRelay\Client::subscribe(): Argument #2 ($name) must have 1 to 127 bytes
ValueError: RatchetRelay\Client::subscribe(): Argument #2 ($name) must have 1 to 127 bytes
ValueError: RatchetRelay\Client::subscribe(): Argument #1 ($topic) must have 1 to 255 bytes
ValueError: RatchetRelay\Client::subscribe(): Argument #1 ($topic) must not contain any null bytes
RatchetRelay\Exception\ServerException: UnknownTopic, retryable false
bool(true)
Error: Trying to clone an uncloneable object of class RatchetRelay\Messaging\Subscription
Exception: Serialization of 'RatchetRelay\Messaging\Subscription' is not allowed
the subscription outlives its client
Error: RatchetRelay\Client is closed
no batch
7=g
