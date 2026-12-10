--TEST--
Client: a persistent connection is kept for the next client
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

function idle(): string
{
    ob_start();
    (new ReflectionExtension('ratchet'))->info();
    preg_match('/Idle persistent connections => (\d+)/', ob_get_clean(), $m);
    return $m[1];
}

$topic = getenv('RATCHET_TEST_TOPIC');

echo idle(), "\n";
$a = ratchet_test_client();
$a->send($topic, ratchet_test_message('a'));
echo idle(), "\n";
$a->close();
echo idle(), "\n";

/* The next client takes the connection, a second one at the same time opens its own. */
$b = ratchet_test_client();
echo idle(), "\n";
$c = ratchet_test_client();
var_dump($b->send($topic, ratchet_test_message('b')), $c->send($topic, ratchet_test_message('c')));
unset($b, $c);
echo idle(), "\n";

/* A client that is not persistent leaves the pool alone and closes its connection. */
$d = ratchet_test_client(persistent: false);
echo idle(), "\n";
$d->close();
echo idle(), "\n";
?>
--EXPECT--
0
0
1
0
enum(RatchetRelay\Messaging\PublishResult::Published)
enum(RatchetRelay\Messaging\PublishResult::Published)
2
2
2
