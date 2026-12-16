--TEST--
Subscriptions: a standby takes over when the active consumer closes; the start of a new name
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
use RatchetRelay\Messaging\{Batch, IncomingMessage, SeekPosition, StartPosition, SubscribeOptions};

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
$topic = ratchet_test_fresh_topic($client, 'php-sub-standby');
ratchet_test_publish($client, $topic, 'a', 'b', 'c');

echo "the first consumer of a name is active, the second stands by\n";
$active = $client->subscribe($topic, 'standby');
$standby = $client->subscribe($topic, 'standby');
$batch = $active->take(5000);
show($batch);
$batch->ackTo(1);
show($standby->take(500));
attempt(fn() => $standby->seek(SeekPosition::earliest()));

echo "the standby takes over after the last ack\n";
$active->close();
$batch = $standby->take(5000);
show($batch);
$batch->ack();
$standby->close();

echo "a new name starts where its start says\n";
show($client->subscribe($topic, 'start-resume')->take(5000));
show($client->subscribe($topic, 'start-earliest', new SubscribeOptions(start: StartPosition::Earliest))->take(5000));
$latest = $client->subscribe($topic, 'start-latest', new SubscribeOptions(start: StartPosition::Latest));
show($latest->take(300));
$client->send($topic, ratchet_test_message('d'));
show($latest->take(5000));
$latest->take(0);

echo "a name with a place resumes there, whatever the start\n";
$sub = $client->subscribe($topic, 'start-place');
$sub->take(5000)->ackTo(2);
$sub->close();
show($client->subscribe($topic, 'start-place', new SubscribeOptions(start: StartPosition::Latest))->take(5000));

ratchet_test_busy(fn() => $client->admin()->topics()->delete($topic));
?>
--EXPECT--
the first consumer of a name is active, the second stands by
1=a 2=b 3=c
no batch
RatchetRelay\Exception\ServerException: BadRequest, retryable false
the standby takes over after the last ack
2=b 3=c
a new name starts where its start says
1=a 2=b 3=c
1=a 2=b 3=c
no batch
4=d
a name with a place resumes there, whatever the start
3=c 4=d
