--TEST--
Subscriptions: messages that come again are marked redelivered, after a lost connection, a takeover and a seek back
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--XFAIL--
librr_client at ratchet-server a88d115 reads the redelivered flag from each entry of a batch, but the server sets it only in the head of the batch: isRedelivered() is always false
--FILE--
<?php
require __DIR__ . '/server.inc';

use RatchetRelay\Client;
use RatchetRelay\Messaging\{Batch, Delivery, SeekPosition};

function show(?Batch $batch): void
{
    echo $batch === null ? 'no batch' : implode(' ', array_map(
        fn(Delivery $d) => $d->sequence() . ($d->isRedelivered() ? ' again' : ' new'),
        $batch->deliveries())), "\n";
}

$admin = ratchet_test_client(persistent: false);
$topic = ratchet_test_fresh_topic($admin, 'php-sub-redelivered');
ratchet_test_publish($admin, $topic, 'a', 'b', 'c');

echo "a lost connection\n";
$relay = ratchet_test_relay(getenv('RATCHET_TEST_NODE'));
$client = new Client([$relay->address], ratchet_test_tls(), getenv('RATCHET_TEST_SERVER_ID'), persistent: false);
$sub = $client->subscribe($topic, 'lost');
show($sub->take(5000));
$relay->command('cut');
show($sub->take(5000));
$sub->close();

echo "a takeover\n";
$active = $admin->subscribe($topic, 'takeover');
$standby = $admin->subscribe($topic, 'takeover');
show($active->take(5000));
$active->close();
show($standby->take(5000));
$standby->close();

echo "a seek back\n";
$sub = $admin->subscribe($topic, 'seek-back');
show($sub->take(5000));
$sub->seek(SeekPosition::earliest());
show($sub->take(5000));
$sub->close();

$relay->stop();
$admin->admin()->topics()->delete($topic);
?>
--EXPECT--
a lost connection
1 new 2 new 3 new
1 again 2 again 3 again
a takeover
1 new 2 new 3 new
1 again 2 again 3 again
a seek back
1 new 2 new 3 new
1 again 2 again 3 again
