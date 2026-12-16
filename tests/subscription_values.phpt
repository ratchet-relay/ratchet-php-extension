--TEST--
Subscriptions: SeekPosition, SubscribeOptions, StartPosition and SubscriptionEndedException without a server
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\Exception\{ErrorCode, RatchetException, SubscriptionEndedException};
use RatchetRelay\Messaging\{Batch, IncomingMessage, SeekPosition, StartPosition, SubscribeOptions, Subscription};

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

echo "SeekPosition\n";
var_dump(SeekPosition::earliest(), SeekPosition::latest(), SeekPosition::sequence(42));
var_dump(SeekPosition::time(new DateTimeImmutable('2026-12-15 10:00:00.123456 UTC')));
var_dump(SeekPosition::time(new DateTime('@0')));
// The time zone does not change the moment.
var_dump(SeekPosition::time(new DateTimeImmutable('2026-12-15 11:00:00.5 +01:00')) == SeekPosition::time(new DateTimeImmutable('2026-12-15 10:00:00.5 UTC')));
attempt(fn() => SeekPosition::sequence(0));
attempt(fn() => SeekPosition::sequence(-1));
attempt(fn() => SeekPosition::time(new DateTimeImmutable('1969-12-31 23:59:59 UTC')));
attempt(fn() => new SeekPosition());
attempt(fn() => clone SeekPosition::earliest());
attempt(fn() => serialize(SeekPosition::earliest()));

echo "SubscribeOptions\n";
$o = new SubscribeOptions();
var_dump($o->batchMaxMessages(), $o->batchMaxBytes(), $o->start());
$o = new SubscribeOptions(batchMaxMessages: 500, batchMaxBytes: 1 << 20, start: StartPosition::Earliest);
var_dump($o->batchMaxMessages(), $o->batchMaxBytes(), $o->start());
var_dump((new SubscribeOptions(4096, 1))->batchMaxMessages());
attempt(fn() => new SubscribeOptions(0));
attempt(fn() => new SubscribeOptions(4097));
attempt(fn() => new SubscribeOptions(null, 0));
attempt(fn() => new SubscribeOptions(null, 1 << 32));
attempt(fn() => $o->__construct(1));

echo "StartPosition\n";
var_dump(StartPosition::cases());

echo "Subscription, Batch and IncomingMessage\n";
attempt(fn() => new Subscription());
attempt(fn() => new Batch());
attempt(fn() => new IncomingMessage());

echo "SubscriptionEndedException\n";
$e = new SubscriptionEndedException('ended', ErrorCode::TopicDeleted);
var_dump($e instanceof RatchetException, $e->isRetryable(), $e->errorCode(), $e->getMessage());
var_dump((new SubscriptionEndedException('closed', null))->errorCode());
?>
--EXPECTF--
SeekPosition
object(RatchetRelay\Messaging\SeekPosition)#%d (1) {
  ["kind"]=>
  string(8) "earliest"
}
object(RatchetRelay\Messaging\SeekPosition)#%d (1) {
  ["kind"]=>
  string(6) "latest"
}
object(RatchetRelay\Messaging\SeekPosition)#%d (2) {
  ["kind"]=>
  string(8) "sequence"
  ["sequence"]=>
  int(42)
}
object(RatchetRelay\Messaging\SeekPosition)#%d (2) {
  ["kind"]=>
  string(4) "time"
  ["timeMicros"]=>
  int(1797328800123456)
}
object(RatchetRelay\Messaging\SeekPosition)#%d (2) {
  ["kind"]=>
  string(4) "time"
  ["timeMicros"]=>
  int(0)
}
bool(true)
ValueError: RatchetRelay\Messaging\SeekPosition::sequence(): Argument #1 ($sequence) must be 1 or more
ValueError: RatchetRelay\Messaging\SeekPosition::sequence(): Argument #1 ($sequence) must be 1 or more
ValueError: RatchetRelay\Messaging\SeekPosition::time(): Argument #1 ($time) must not be before 1970
Error: Call to private RatchetRelay\Messaging\SeekPosition::__construct() from global scope
Error: Trying to clone an uncloneable object of class RatchetRelay\Messaging\SeekPosition
Exception: Serialization of 'RatchetRelay\Messaging\SeekPosition' is not allowed
SubscribeOptions
NULL
NULL
enum(RatchetRelay\Messaging\StartPosition::Resume)
int(500)
int(1048576)
enum(RatchetRelay\Messaging\StartPosition::Earliest)
int(4096)
ValueError: RatchetRelay\Messaging\SubscribeOptions::__construct(): Argument #1 ($batchMaxMessages) must be from 1 to 4096
ValueError: RatchetRelay\Messaging\SubscribeOptions::__construct(): Argument #1 ($batchMaxMessages) must be from 1 to 4096
ValueError: RatchetRelay\Messaging\SubscribeOptions::__construct(): Argument #2 ($batchMaxBytes) must be from 1 to 4294967295
ValueError: RatchetRelay\Messaging\SubscribeOptions::__construct(): Argument #2 ($batchMaxBytes) must be from 1 to 4294967295
Error: Cannot modify readonly property RatchetRelay\Messaging\SubscribeOptions::$batchMaxMessages
StartPosition
array(3) {
  [0]=>
  enum(RatchetRelay\Messaging\StartPosition::Resume)
  [1]=>
  enum(RatchetRelay\Messaging\StartPosition::Earliest)
  [2]=>
  enum(RatchetRelay\Messaging\StartPosition::Latest)
}
Subscription, Batch and IncomingMessage
Error: Call to private RatchetRelay\Messaging\Subscription::__construct() from global scope
Error: Call to private RatchetRelay\Messaging\Batch::__construct() from global scope
Error: Call to private RatchetRelay\Messaging\IncomingMessage::__construct() from global scope
SubscriptionEndedException
bool(true)
bool(false)
enum(RatchetRelay\Exception\ErrorCode::TopicDeleted)
string(5) "ended"
NULL
