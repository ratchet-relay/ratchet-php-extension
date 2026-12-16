--TEST--
Subscriptions: seek to the earliest, the latest, a sequence and a time; batches from before a seek ack nothing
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

use RatchetRelay\Exception\ServerException;
use RatchetRelay\Messaging\{Batch, IncomingMessage, SeekPosition};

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

function show(?Batch $batch): void
{
    echo $batch === null ? 'no batch' : implode(' ', array_map(fn(IncomingMessage $d) => $d->sequence() . '=' . $d->value(), $batch->messages())), "\n";
}

$client = ratchet_test_client(persistent: false);
$topic = ratchet_test_fresh_topic($client, 'php-sub-seek');
ratchet_test_publish($client, $topic, 'a', 'b', 'c');
usleep(20000);
ratchet_test_publish($client, $topic, 'd', 'e');

$sub = $client->subscribe($topic, 'seek');
$first = $sub->take(5000);
show($first);
$times = array_map(fn(IncomingMessage $d) => $d->commitTime(), $first->messages());

echo "sequence\n";
$sub->seek(SeekPosition::sequence(4));
show($sub->take(5000));
$sub->seek(SeekPosition::sequence(2));
show($sub->take(5000));

echo "earliest\n";
$sub->seek(SeekPosition::earliest());
show($sub->take(5000));

echo "time: the first message at or after it\n";
$sub->seek(SeekPosition::time($times[3]));
show($sub->take(5000));
$sub->seek(SeekPosition::time($times[2]->modify('+1 microsecond')));
show($sub->take(5000));
$sub->seek(SeekPosition::time(new DateTimeImmutable('2000-01-01')));
show($sub->take(5000));

echo "a time after the last message is the latest\n";
$sub->seek(SeekPosition::time(new DateTimeImmutable('+1 hour')));
show($sub->take(300));
$client->send($topic, ratchet_test_message('f'));
show($sub->take(5000));

echo "latest\n";
$sub->seek(SeekPosition::latest());
show($sub->take(300));
$client->send($topic, ratchet_test_message('g'));
show($sub->take(5000));

echo "the sequence after the last waits for the next message; one past it is refused\n";
$sub->seek(SeekPosition::sequence(8));
show($sub->take(300));
attempt(fn() => $sub->seek(SeekPosition::sequence(9)));
// A refusal keeps the subscription.
$sub->seek(SeekPosition::sequence(7));
show($sub->take(5000));

echo "a batch from before a seek acks nothing\n";
$sub->seek(SeekPosition::earliest());
$sub->take(5000)->ack();
$sub->seek(SeekPosition::sequence(1));
$first->ack();
$sub->close();
$sub = $client->subscribe($topic, 'seek');
show($sub->take(5000));
$sub->close();

ratchet_test_busy(fn() => $client->admin()->topics()->delete($topic));
?>
--EXPECT--
1=a 2=b 3=c 4=d 5=e
sequence
4=d 5=e
2=b 3=c 4=d 5=e
earliest
1=a 2=b 3=c 4=d 5=e
time: the first message at or after it
4=d 5=e
4=d 5=e
1=a 2=b 3=c 4=d 5=e
a time after the last message is the latest
no batch
6=f
latest
no batch
7=g
the sequence after the last waits for the next message; one past it is refused
no batch
RatchetRelay\Exception\ServerException: BadRequest, retryable false
7=g
a batch from before a seek acks nothing
1=a 2=b 3=c 4=d 5=e 6=f 7=g
