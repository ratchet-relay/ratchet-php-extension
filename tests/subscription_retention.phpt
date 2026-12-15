--TEST--
Subscriptions: a place that retention deleted is refused with CursorBehindRetention; StartPosition::Earliest skips the deleted messages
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

use RatchetRelay\Admin\{Retention, TopicOptions};
use RatchetRelay\Exception\{ErrorCode, ServerException};
use RatchetRelay\Messaging\{StartPosition, SubscribeOptions};

$client = ratchet_test_client(persistent: false);

// Retention deletes whole segment files: the smallest is 16 MB. scripts/local-rrd.sh has the
// server look for old files every second.
$topic = ratchet_test_fresh_topic($client, 'php-sub-retention', new TopicOptions(
    partitions: 1,
    segmentBytes: 16 << 20,
    retention: Retention::ofMillis(2000),
));

ratchet_test_publish($client, $topic, 'first');
$sub = $client->subscribe($topic, 'behind');
$sub->take(5000)->ack();
$sub->close();

// Fill the first segment, so that the next message starts a second one.
$big = str_repeat('x', 1000000);
ratchet_test_publish($client, $topic, ...array_fill(0, 17, $big));
ratchet_test_publish($client, $topic, 'second file');

// A file goes when the first message of the next file is older than the retention, counted
// back from the newest commit: a message after the retention time lets the first file go.
sleep(3);
ratchet_test_publish($client, $topic, 'last');

echo "the place of the name was deleted\n";
$refused = null;

for ($i = 0; $i < 300 && $refused === null; $i++) {
    try {
        $client->subscribe($topic, 'behind')->close();
        usleep(100000);
    } catch (ServerException $e) {
        if ($e->errorCode() !== ErrorCode::CursorBehindRetention) {
            throw $e;
        }

        $refused = $e;
    }
}

var_dump($refused?->errorCode(), $refused?->isRetryable());

echo "Earliest skips the deleted messages; the place is usable again after\n";
$sub = $client->subscribe($topic, 'behind', new SubscribeOptions(batchMaxMessages: 1, start: StartPosition::Earliest));
$first = $sub->take(5000)->deliveries()[0]->sequence();
var_dump($first > 2);
$sub->close();
$sub = $client->subscribe($topic, 'behind');
var_dump($sub->take(5000)->deliveries()[0]->sequence() === $first);
$sub->close();

ratchet_test_busy(fn() => $client->admin()->topics()->delete($topic));
?>
--EXPECT--
the place of the name was deleted
enum(RatchetRelay\Exception\ErrorCode::CursorBehindRetention)
bool(false)
Earliest skips the deleted messages; the place is usable again after
bool(true)
bool(true)
