--TEST--
MessageId::fromParts() gives the ids of the specification
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\Messaging\MessageId;

/* The vectors of the message id specification, shared by every Ratchet SDK. */
$vectors = [
    ['3cca6d6f-a614-8975-9972-76c8a4f45345', ['order-1234']],
    ['f02e5d1b-fb95-8ffe-bce2-2ae0a2f2151a', ['order', '1234', 'created']],
    ['94b9936a-36b3-8b27-b978-ac7ca60eb684', ['ab', 'c']],
    ['926e8575-fe40-8a78-9875-5739a1c59248', ['a', 'bc']],
    ['641c94d3-c05b-84ff-8ef5-b0fd5eb03148', ['']],
    ['f0713ea2-6a8f-8b5a-9309-10872c635d7f', ['', '']],
    ['a43d257e-7abc-8d15-ace0-a58a2f4455a2', ["caf\u{e9}"]],
    ['ca189930-f1e4-8cbb-a6cc-49bc1dd27456', ["cafe\u{301}"]],
    ['8d0531ff-bc36-829a-b5ab-9f0fcdf0918c', ["\u{65e5}\u{672c}", "\u{1f600}"]],
    ['eaa8bdd3-f404-8b52-aaa2-74e78d76302e', [str_repeat('x', 300)]],
];

foreach ($vectors as [$want, $parts]) {
    $got = (string) MessageId::fromParts(...$parts);
    echo $got === $want ? "ok\n" : "FAIL: $got, not $want\n";
}

try {
    MessageId::fromParts();
} catch (ArgumentCountError $e) {
    echo get_class($e), "\n";
}

try {
    MessageId::fromParts('a', []);
} catch (TypeError $e) {
    echo $e->getMessage(), "\n";
}
?>
--EXPECT--
ok
ok
ok
ok
ok
ok
ok
ok
ok
ok
ArgumentCountError
RatchetRelay\Messaging\MessageId::fromParts(): Argument #2 must be of type string, array given
