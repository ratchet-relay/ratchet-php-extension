--TEST--
Protobuf: a build without --enable-ratchet-protobuf says so when the schemas are asked for
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
if (class_exists(RatchetRelay\Extension\Protobuf\CompiledSchema::class)) {
    die('skip built with protobuf');
}
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

$extensions = ratchet_test_client(persistent: false)->admin()->extensions();

try {
    $extensions->protobuf();
    echo "no error\n";
} catch (Error $e) {
    echo get_class($e), ': ', $e->getMessage(), "\n";
}

/* The raw call does not need the library. */
try {
    $extensions->call('rr_protobuf', 'list', getenv('RATCHET_TEST_TOPIC'));
    echo "no error\n";
} catch (RatchetRelay\Exception\ServerException $e) {
    echo $e->errorCode()->name, "\n";
}
?>
--EXPECT--
Error: The ratchet extension was built without protobuf support: build it with --enable-ratchet-protobuf
ExtUnknownOp
