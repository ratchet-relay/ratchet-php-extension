--TEST--
Protobuf: a build without --enable-ratchet-protobuf has the interface and the values
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
if (class_exists(RatchetRelay\Extension\Protobuf\CompiledSchema::class)) {
    die('skip built with protobuf');
}
?>
--FILE--
<?php
use RatchetRelay\Exception\{ExtensionCommandException, SchemaCompileException};
use RatchetRelay\Extension\Protobuf\{CompiledSchema, MessageViolation, ProtobufSchema, ProtobufSchemas, ProtobufSchemasInterface, SchemaState, SchemaVersion, ViolationCode};

var_dump(class_exists(ProtobufSchemas::class), class_exists(CompiledSchema::class));
var_dump(interface_exists(ProtobufSchemasInterface::class), ProtobufSchemasInterface::CODE_NOT_LEADER);
var_dump((new ReflectionMethod(RatchetRelay\Admin\ExtensionsInterface::class, 'protobuf'))->getReturnType()->getName());
var_dump((new ReflectionMethod(RatchetRelay\Admin\Extensions::class, 'protobuf'))->getReturnType()->getName());

$stored = new ProtobufSchema(1, SchemaState::Active, 's.O', ['o.proto' => 'syntax = "proto3";']);
var_dump($stored->version(), $stored->state(), (new SchemaVersion(1, SchemaState::Retired))->state());
var_dump((new MessageViolation(ViolationCode::Utf8, 1, [], 2, 'text'))->code());
var_dump((new ExtensionCommandException('m', 'rr_protobuf', 'register', 4, ''))->isRetryable());
var_dump((new SchemaCompileException('m', null, 0, 0, '', 'reason'))->reason());

/* A fake of the interface works here too: code that takes it is tested without the library. */
final class FakeSchemas implements ProtobufSchemasInterface
{
    public function register(string $topic, string $rootMessage, array $files): int { return 1; }
    public function registerFiles(string $topic, string $rootMessage, array $paths): int { return 1; }
    public function list(string $topic): array { return [new SchemaVersion(1, SchemaState::Active)]; }
    public function get(string $topic, ?int $version = null): ?ProtobufSchema { return null; }
    public function deprecate(string $topic, int $version): void {}
    public function retire(string $topic, int $version): void {}
    public function purge(string $topic, int $version): void {}
    public function compileAccepted(string $topic): ?CompiledSchema { return null; }
}

$fake = new FakeSchemas();
var_dump($fake->register('orders', 's.O', []), count($fake->list('orders')), $fake->compileAccepted('orders'));
?>
--EXPECT--
bool(false)
bool(false)
bool(true)
int(7)
string(56) "RatchetRelay\Extension\Protobuf\ProtobufSchemasInterface"
string(56) "RatchetRelay\Extension\Protobuf\ProtobufSchemasInterface"
int(1)
enum(RatchetRelay\Extension\Protobuf\SchemaState::Active)
enum(RatchetRelay\Extension\Protobuf\SchemaState::Retired)
enum(RatchetRelay\Extension\Protobuf\ViolationCode::Utf8)
bool(true)
string(6) "reason"
int(1)
int(1)
NULL
