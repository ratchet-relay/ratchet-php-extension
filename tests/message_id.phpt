--TEST--
MessageId: random, bytes, UUID text, comparison
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\Messaging\MessageId;

$r = MessageId::random();
var_dump(strlen($r->toBytes()), preg_match('/^[0-9a-f]{8}-[0-9a-f]{4}-4[0-9a-f]{3}-[89ab][0-9a-f]{3}-[0-9a-f]{12}$/', (string) $r));
var_dump($r == MessageId::random());

$id = MessageId::fromUuid('0F8E2A4C-1B2D-4E3F-8A9B-0C1D2E3F4A5B');
var_dump($id->toUuid(), (string) $id, bin2hex($id->toBytes()));
var_dump($id->equals(MessageId::fromBytes($id->toBytes())), $id == MessageId::fromBytes($id->toBytes()));
var_dump($id->equals($r), $id == $r);
var_dump($id);

$bad = [
    fn() => MessageId::fromBytes('short'),
    fn() => MessageId::fromBytes(str_repeat("\0", 16)),
    fn() => MessageId::fromUuid('0f8e2a4c1b2d4e3f8a9b0c1d2e3f4a5b'),
    fn() => MessageId::fromUuid('0f8e2a4c-1b2d-4e3f-8a9b-0c1d2e3f4a5g'),
    fn() => MessageId::fromUuid('00000000-0000-0000-0000-000000000000'),
    fn() => new MessageId(),
    fn() => clone $id,
    fn() => serialize($id),
];

foreach ($bad as $f) {
    try {
        $f();
        echo "no error\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}
?>
--EXPECTF--
int(16)
int(1)
bool(false)
string(36) "0f8e2a4c-1b2d-4e3f-8a9b-0c1d2e3f4a5b"
string(36) "0f8e2a4c-1b2d-4e3f-8a9b-0c1d2e3f4a5b"
string(32) "0f8e2a4c1b2d4e3f8a9b0c1d2e3f4a5b"
bool(true)
bool(true)
bool(false)
bool(false)
object(RatchetRelay\Messaging\MessageId)#%d (1) {
  ["uuid"]=>
  string(36) "0f8e2a4c-1b2d-4e3f-8a9b-0c1d2e3f4a5b"
}
ValueError: RatchetRelay\Messaging\MessageId::fromBytes(): Argument #1 ($bytes) must have 16 bytes, not 5
ValueError: RatchetRelay\Messaging\MessageId::fromBytes(): Argument #1 ($bytes) must not be all zeros
ValueError: RatchetRelay\Messaging\MessageId::fromUuid(): Argument #1 ($uuid) must be a UUID in text form, 36 characters
ValueError: RatchetRelay\Messaging\MessageId::fromUuid(): Argument #1 ($uuid) must be a UUID in text form, 36 characters
ValueError: RatchetRelay\Messaging\MessageId::fromUuid(): Argument #1 ($uuid) must not be the nil UUID
Error: Call to private RatchetRelay\Messaging\MessageId::__construct() from global scope
Error: Trying to clone an uncloneable object of class RatchetRelay\Messaging\MessageId
Exception: Serialization of 'RatchetRelay\Messaging\MessageId' is not allowed
