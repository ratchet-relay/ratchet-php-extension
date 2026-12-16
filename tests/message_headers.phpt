--TEST--
The headers of an OutgoingMessage: the rules of librr_client, checked before anything is sent
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\Messaging\{OutgoingMessage, MessageId};

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

$id = MessageId::random();
$m = fn(array $headers) => new OutgoingMessage($id, 'v', $headers);

echo "a message keeps its headers in their order\n";
$headers = ['b' => '2', 'a' => '1', '123' => 'digits'];
$message = $m($headers);
var_dump($message->headers());
$headers['c'] = '3';
var_dump(count($message->headers()));
var_dump((new OutgoingMessage($id, 'v'))->headers());

echo "names and values at the limits\n";
attempt(fn() => $m([str_repeat('a', 32) => str_repeat("\0", 512)]));
attempt(fn() => $m(['A.b_c-9' => '', 'rr' => 'x', 'xrr.x' => 'x', 7 => 'x', -1 => 'x']));
attempt(fn() => $m(array_fill_keys(['h1', 'h2', 'h3', 'h4', 'h5', 'h6', 'h7', 'h8'], 'x')));

echo "headers outside the rules\n";
attempt(fn() => $m(array_fill_keys(['h1', 'h2', 'h3', 'h4', 'h5', 'h6', 'h7', 'h8', 'h9'], 'x')));
attempt(fn() => $m(['' => 'x']));
attempt(fn() => $m([str_repeat('a', 33) => 'x']));
attempt(fn() => $m(['a b' => 'x']));
attempt(fn() => $m(["caf\u{e9}" => 'x']));
attempt(fn() => $m(['rr.x' => 'x']));
attempt(fn() => $m(['Rr.x' => 'x']));
attempt(fn() => $m(['a' => str_repeat('x', 513)]));
attempt(fn() => $m(['a' => 1]));
attempt(fn() => $m(['a' => null]));
attempt(fn() => $m(['x', 'y']));

echo "names compare without case\n";
attempt(fn() => $m(['trace-id' => 'a', 'Trace-Id' => 'b']));
attempt(fn() => $m(['A' => '1', 'b' => '2', 'a' => '3']));
$message = $m(['Trace-Id' => 'abc', '42' => 'n', '-1' => 'm']);
var_dump(array_keys($message->headers()));
var_dump($message->header('trace-id'), $message->header('TRACE-ID'), $message->header('42'), $message->header('-1'), $message->header('trace'), $message->header(''));
?>
--EXPECT--
a message keeps its headers in their order
array(3) {
  ["b"]=>
  string(1) "2"
  ["a"]=>
  string(1) "1"
  [123]=>
  string(6) "digits"
}
int(3)
array(0) {
}
names and values at the limits
no error
no error
no error
headers outside the rules
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have at most 8 headers
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have names of 1 to 32 bytes of letters, digits, '.', '_' and '-', "" given
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have names of 1 to 32 bytes of letters, digits, '.', '_' and '-', "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa" given
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have names of 1 to 32 bytes of letters, digits, '.', '_' and '-', "a b" given
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have names of 1 to 32 bytes of letters, digits, '.', '_' and '-', "café" given
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must not have names that start with "rr." in any case, "rr.x" given: those names are the broker's
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must not have names that start with "rr." in any case, "Rr.x" given: those names are the broker's
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have values of at most 512 bytes, "a" has 513
TypeError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have string values, int given for "a"
TypeError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must have string values, null given for "a"
no error
names compare without case
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must not repeat a name in any case, "Trace-Id" repeats "trace-id"
ValueError: RatchetRelay\Messaging\OutgoingMessage::__construct(): Argument #3 ($headers) must not repeat a name in any case, "a" repeats "A"
array(3) {
  [0]=>
  string(8) "Trace-Id"
  [1]=>
  int(42)
  [2]=>
  int(-1)
}
string(3) "abc"
string(3) "abc"
string(1) "n"
string(1) "m"
NULL
NULL
