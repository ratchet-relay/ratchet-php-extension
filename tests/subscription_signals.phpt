--TEST--
Subscriptions: a take() that waits runs pcntl signal handlers, and returns null after one
--EXTENSIONS--
ratchet
pcntl
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

use RatchetRelay\Exception\SubscriptionEndedException;

$client = ratchet_test_client(persistent: false);
$topic = ratchet_test_fresh_topic($client, 'php-sub-signals');
$sub = $client->subscribe($topic, 'signals');

pcntl_async_signals(true);
$signals = 0;
pcntl_signal(SIGALRM, function () use (&$signals) {
    $signals++;
});

echo "a take with no timeout\n";
pcntl_alarm(1);
$started = hrtime(true);
var_dump($sub->take());
$ms = (hrtime(true) - $started) / 1e6;
var_dump($signals, $ms > 900 && $ms < 2500);

echo "a take with a long timeout\n";
pcntl_alarm(1);
$started = hrtime(true);
var_dump($sub->take(60000));
$ms = (hrtime(true) - $started) / 1e6;
var_dump($signals, $ms > 900 && $ms < 2500);

echo "a handler that closes the subscription\n";
pcntl_signal(SIGALRM, function () use ($sub) {
    $sub->close();
});
pcntl_alarm(1);
var_dump($sub->take());

try {
    $sub->take(0);
} catch (SubscriptionEndedException $e) {
    var_dump($e->errorCode());
}

echo "a handler that throws\n";
$sub = $client->subscribe($topic, 'signals');
pcntl_signal(SIGALRM, function () {
    throw new RuntimeException('stop');
});
pcntl_alarm(1);

try {
    $sub->take();
} catch (RuntimeException $e) {
    echo $e->getMessage(), "\n";
}

// The subscription goes on.
$client->send($topic, ratchet_test_message('a'));
var_dump(count($sub->take(5000)->deliveries()));
ratchet_test_busy(fn() => $client->admin()->topics()->delete($topic));
?>
--EXPECT--
a take with no timeout
NULL
int(1)
bool(true)
a take with a long timeout
NULL
int(2)
bool(true)
a handler that closes the subscription
NULL
NULL
a handler that throws
stop
int(1)
