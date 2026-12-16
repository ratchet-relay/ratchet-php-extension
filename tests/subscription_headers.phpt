--TEST--
Subscriptions: a delivered message has the headers it was sent with, in their order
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

use RatchetRelay\Messaging\{IncomingMessage, MessageId, OutgoingMessage};

$client = ratchet_test_client(persistent: false);
$topic = ratchet_test_fresh_topic($client, 'php-sub-headers');

$full = [];
for ($i = 0; $i < 8; $i++) {
    $full["h$i"] = str_repeat(chr(ord('a') + $i), 512);
}

$messages = [
    new OutgoingMessage(MessageId::fromParts('headers', '1'), 'none'),
    new OutgoingMessage(MessageId::fromParts('headers', '2'), 'some', [
        'trace-id' => 'abc',
        'Kind' => '',
        '42' => "\0bytes\xff",
    ]),
    new OutgoingMessage(MessageId::fromParts('headers', '3'), '', $full),
];

foreach ($messages as $m) {
    var_dump(ratchet_test_busy(fn() => $client->send($topic, $m))->name);
}

$sub = $client->subscribe($topic, 'headers');
$messages = [];
while (count($messages) < 3 && ($batch = $sub->take(5000)) !== null) {
    array_push($messages, ...$batch->messages());
    $batch->ack();
}

[$none, $some, $all] = $messages;
var_dump($none->headers(), $none->header('trace-id'));
var_dump(array_map('bin2hex', $some->headers()));
var_dump($some->header('trace-id'), $some->header('Kind'), $some->header('kind'), bin2hex($some->header('42')), $some->header('missing'));
/* Names compare without case; the name keeps the case it was sent in. */
var_dump($some->header('TRACE-ID'), array_keys($some->headers())[1]);
var_dump($all->headers() === $full);

// The array returned is a copy: changing it changes nothing in the message.
$list = $some->headers();
$list['extra'] = 'x';
var_dump(count($some->headers()));

$sub->close();
ratchet_test_busy(fn() => $client->admin()->topics()->delete($topic));
?>
--EXPECT--
string(9) "Published"
string(9) "Published"
string(9) "Published"
array(0) {
}
NULL
array(3) {
  ["trace-id"]=>
  string(6) "616263"
  ["Kind"]=>
  string(0) ""
  [42]=>
  string(14) "006279746573ff"
}
string(3) "abc"
string(0) ""
string(0) ""
string(14) "006279746573ff"
NULL
string(3) "abc"
string(4) "Kind"
bool(true)
int(3)
