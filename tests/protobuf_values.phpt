--TEST--
Protobuf: compile a schema and validate messages without a server, the values and a fake
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
if (!class_exists(RatchetRelay\Extension\Protobuf\CompiledSchema::class)) {
    die('skip built without protobuf');
}
?>
--FILE--
<?php
use RatchetRelay\Exception\{ExtensionCommandException, RatchetException, SchemaCompileException};
use RatchetRelay\Extension\Protobuf\{CompiledSchema, MessageViolation, ProtobufSchema, ProtobufSchemas, ProtobufSchemasInterface, SchemaState, SchemaVersion, ViolationCode};

$order = <<<'PROTO'
syntax = "proto3";
package shop.v1;
import "money.proto";
message Order {
  string id = 1;
  repeated Line lines = 2;
  Money total = 3;
  Status status = 4;
  oneof pay { string card = 5; string iban = 6; }
}
message Line { string sku = 1; uint32 count = 2; }
enum Status { STATUS_UNKNOWN = 0; STATUS_PAID = 1; }
PROTO;
$money = "syntax = \"proto3\";\npackage shop.v1;\nmessage Money { int64 units = 1; string currency = 2; }\n";
$files = ['order.proto' => $order, 'money.proto' => $money];

$schema = CompiledSchema::compile('shop.v1.Order', $files);
var_dump($schema->rootMessage());

/* id "o1", one line (sku "ab", count 3), total 5 EUR, status paid, card "c". */
$valid = "\x0a\x02o1" . "\x12\x06\x0a\x02ab\x10\x03" . "\x1a\x07\x08\x05\x12\x03EUR" . "\x20\x01" . "\x2a\x01c";
var_dump($schema->validate($valid), $schema->validate(''));

$bad = [
    'cut short' => "\x0a\x05o1",
    'unknown field' => "\x78\x01",
    'unknown enum number' => "\x20\x07",
    'not UTF-8' => "\x0a\x02\xff\xfe",
    'two of a oneof' => "\x2a\x01c\x32\x01d",
    'unknown field in a line' => "\x12\x04\x10\x01\x18\x01",
    'a number for a string' => "\x08\x01",
    'a field twice' => "\x0a\x01a\x0a\x01b",
];

foreach ($bad as $what => $message) {
    $v = $schema->validate($message);
    echo $what, ': ', $v->code()->name, ' field ', $v->field(), ' path [', implode('.', $v->path()), '] offset ', $v->offset(), ' "', $v->text(), "\"\n";
}

/* The same from files on disk, named by their base name. */
$dir = sys_get_temp_dir() . '/ratchet-pb-' . getmypid();
mkdir($dir);
file_put_contents("$dir/order.proto", $order);
file_put_contents("$dir/money.proto", $money);
$disk = CompiledSchema::compileFiles('shop.v1.Order', ["$dir/order.proto", "$dir/money.proto"]);
var_dump($disk->validate($valid), $disk->validate("\x78\x01")->code());

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (SchemaCompileException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' [', var_export($e->sourceFile(), true), ' ', $e->sourceLine(), ':', $e->sourceColumn(), ' ', var_export($e->subject(), true), ' ', var_export($e->reason(), true), '] ', var_export($e->isRetryable(), true), "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', str_replace($GLOBALS['dir'], 'DIR', $e->getMessage()), "\n";
    }
}

attempt(fn() => CompiledSchema::compile('shop.v1.Nope', $files));
attempt(fn() => CompiledSchema::compile('shop.v1.Order', ['order.proto' => $order]));
attempt(fn() => CompiledSchema::compile('shop.v1.Order', ['money.proto' => $money, 'order.proto' => $order]));
attempt(fn() => CompiledSchema::compile('O', ['o.proto' => "syntax = \"proto3\";\nmessage O { string id = 1 }"]));
attempt(fn() => CompiledSchema::compile('O', ['o.proto' => "syntax = \"proto3\";\nmessage O { Missing id = 1; }"]));
attempt(fn() => CompiledSchema::compile('O', ['o.proto' => "syntax = \"proto3\";\nmessage O { string a = 1; string b = 1; }"]));
attempt(fn() => CompiledSchema::compile('O', ['o.proto' => 'syntax = "proto2";']));
attempt(fn() => CompiledSchema::compile('O', []));
attempt(fn() => CompiledSchema::compile('', $files));
attempt(fn() => CompiledSchema::compile('O', ['1' => 'syntax = "proto3";']));
attempt(fn() => CompiledSchema::compile('O', ['o.proto' => 1]));
attempt(fn() => CompiledSchema::compile('O', array_fill_keys(array_map(fn($i) => "f$i.proto", range(1, 33)), '')));
attempt(fn() => CompiledSchema::compile('O', ['o.proto' => str_repeat(' ', 300000)]));
attempt(fn() => CompiledSchema::compileFiles('O', ["$dir/none.proto"]));
attempt(fn() => CompiledSchema::compileFiles('O', ["$dir/order.proto", "$dir/../" . basename($dir) . '/order.proto']));
attempt(fn() => CompiledSchema::compileFiles('O', [7]));
attempt(fn() => new CompiledSchema());
attempt(fn() => clone $schema);
attempt(fn() => serialize($schema));

unlink("$dir/order.proto");
unlink("$dir/money.proto");
rmdir($dir);

/* Every result value can be made by hand. */
$version = new SchemaVersion(2, SchemaState::Deprecated);
var_dump($version->version(), $version->state());
$stored = new ProtobufSchema(2, SchemaState::Active, 'shop.v1.Order', $files);
var_dump($stored->version(), $stored->state(), $stored->rootMessage(), array_keys($stored->files()));
$violation = new MessageViolation(ViolationCode::Range, 3, [1, 2], 40, 'text');
var_dump($violation->code(), $violation->field(), $violation->path(), $violation->offset(), $violation->text());
var_dump(array_map(fn($c) => $c->name, SchemaState::cases()), count(ViolationCode::cases()));
var_dump(ProtobufSchemasInterface::CODE_BAD_REQUEST, ProtobufSchemasInterface::CODE_NO_VERSION, ProtobufSchemasInterface::CODE_REFUSED, ProtobufSchemasInterface::CODE_CONFLICT, ProtobufSchemasInterface::CODE_LIMIT, ProtobufSchemasInterface::CODE_INTERNAL, ProtobufSchemasInterface::CODE_NOT_LEADER);

/* Several versions as one schema, as the server merges them: retired ones are left out. */
$proto = fn(string $body) => ['o.proto' => "syntax = \"proto3\";\npackage s;\nmessage O { $body }\n"];
$one = new ProtobufSchema(1, SchemaState::Deprecated, 's.O', $proto('string id = 1;'));
$two = new ProtobufSchema(2, SchemaState::Active, 's.O', $proto('string id = 1; int32 n = 2;'));
$three = new ProtobufSchema(3, SchemaState::Retired, 's.O', $proto('string id = 1; int32 n = 2; bool b = 3;'));
$purged = new ProtobufSchema(4, SchemaState::Retired, '', []);
$merged = CompiledSchema::compileVersions([$two, $purged, $one, $three]);
var_dump($merged->rootMessage(), $merged->versions(), $schema->versions());
var_dump($merged->validate("\x0a\x01a"), $merged->validate("\x10\x05"), $merged->validate("\x18\x01")->text());
var_dump(CompiledSchema::compileVersions([$one])->validate("\x10\x05")->text());

/* A new version is checked against the ones before it, as when it is registered. */
$next = fn(string $body) => [$one, $two, new ProtobufSchema(3, SchemaState::Active, 's.O', $proto($body))];
attempt(fn() => print(implode(',', CompiledSchema::compileVersions($next('string id = 1; int32 n = 2; bool b = 3;'))->versions()) . "\n"));
attempt(fn() => CompiledSchema::compileVersions($next('int32 id = 1; int32 n = 2;')));
attempt(fn() => CompiledSchema::compileVersions($next('string id = 1;')));
attempt(fn() => CompiledSchema::compileVersions($next('repeated string id = 1; int32 n = 2;')));
attempt(fn() => CompiledSchema::compileVersions($next('string id = 1; int32 n = 2')));
attempt(fn() => CompiledSchema::compileVersions([$one, new ProtobufSchema(1, SchemaState::Active, 's.O', $proto('string id = 1;'))]));
attempt(fn() => CompiledSchema::compileVersions([$three, $purged]));
attempt(fn() => CompiledSchema::compileVersions([]));
attempt(fn() => CompiledSchema::compileVersions([$one, 'two']));
attempt(fn() => CompiledSchema::compileVersions(array_map(fn($i) => new ProtobufSchema($i, SchemaState::Active, 's.O', $proto('string id = 1;')), range(1, 17))));

/* The exceptions. */
$e = new ExtensionCommandException('refused', 'rr_protobuf', 'register', ProtobufSchemasInterface::CODE_REFUSED, 'why');
var_dump($e instanceof RatchetException, $e->getMessage(), $e->extension(), $e->op(), $e->commandCode(), $e->text(), $e->isRetryable());
var_dump((new ExtensionCommandException('m', 'rr_protobuf', 'retire', ProtobufSchemasInterface::CODE_CONFLICT, ''))->isRetryable());
var_dump((new ExtensionCommandException('m', 'rr_protobuf', 'retire', ProtobufSchemasInterface::CODE_NOT_LEADER, ''))->isRetryable());
var_dump((new ExtensionCommandException('m', 'other', 'op', 4, ''))->isRetryable());
$e = new SchemaCompileException('bad', 'a.proto', 3, 9, 'Name', 'reason');
var_dump($e->sourceFile(), $e->sourceLine(), $e->sourceColumn(), $e->subject(), $e->reason(), $e->isRetryable(), $e->getLine() === __LINE__ - 1);

/* Code that takes the interface can be tested with a fake. */
final class FakeSchemas implements ProtobufSchemasInterface
{
    /** @var array<int, ProtobufSchema> */
    public array $versions = [];

    public function register(string $topic, string $rootMessage, array $files): int
    {
        CompiledSchema::compile($rootMessage, $files);
        $this->versions[] = new ProtobufSchema(count($this->versions) + 1, SchemaState::Active, $rootMessage, $files);

        return count($this->versions);
    }

    public function registerFiles(string $topic, string $rootMessage, array $paths): int { throw new LogicException('not faked'); }
    public function list(string $topic): array { return array_map(fn($s) => new SchemaVersion($s->version(), $s->state()), $this->versions); }
    public function get(string $topic, ?int $version = null): ?ProtobufSchema { return $this->versions[($version ?? count($this->versions)) - 1] ?? null; }
    public function deprecate(string $topic, int $version): void { throw new LogicException('not faked'); }
    public function retire(string $topic, int $version): void { throw new LogicException('not faked'); }
    public function purge(string $topic, int $version): void { throw new LogicException('not faked'); }
    public function compileAccepted(string $topic): ?CompiledSchema { return $this->versions === [] ? null : CompiledSchema::compileVersions($this->versions); }
}

function register_once(ProtobufSchemasInterface $schemas, string $topic, string $root, array $files): int
{
    $newest = $schemas->get($topic);

    return $newest !== null && $newest->files() === $files ? $newest->version() : $schemas->register($topic, $root, $files);
}

$fake = new FakeSchemas();
var_dump($fake->compileAccepted('orders'));
var_dump(register_once($fake, 'orders', 'shop.v1.Order', $files), register_once($fake, 'orders', 'shop.v1.Order', $files), count($fake->list('orders')));
var_dump($fake->compileAccepted('orders')->versions());
var_dump(is_subclass_of(ProtobufSchemas::class, ProtobufSchemasInterface::class));
var_dump((new ReflectionMethod(RatchetRelay\Admin\ExtensionsInterface::class, 'protobuf'))->getReturnType()->getName());
?>
--EXPECT--
string(13) "shop.v1.Order"
NULL
NULL
cut short: Malformed field 1 path [] offset 2 "malformed bytes 1, offset 2"
unknown field: UnknownField field 15 path [] offset 1 "unknown field 15, offset 1"
unknown enum number: UnknownEnum field 4 path [] offset 2 "unknown enum number in field 4, offset 2"
not UTF-8: Utf8 field 1 path [] offset 2 "invalid UTF-8 in field 1, offset 2"
two of a oneof: Oneof field 6 path [] offset 4 "second member of a oneof, field 6, offset 4"
unknown field in a line: UnknownField field 3 path [2] offset 5 "unknown field 3 at path 2, offset 5"
a number for a string: WireType field 1 path [] offset 1 "wrong wire type for field 1, offset 1"
a field twice: RepeatedSingular field 1 path [] offset 4 "repeated singular field 1, offset 4"
NULL
enum(RatchetRelay\Extension\Protobuf\ViolationCode::UnknownField)
RatchetRelay\Exception\SchemaCompileException: order.proto: the root message is not in the root file: shop.v1.Nope ['order.proto' 0:0 'shop.v1.Nope' 'the root message is not in the root file'] false
RatchetRelay\Exception\SchemaCompileException: order.proto:3:1: the import is not in the bundle: money.proto ['order.proto' 3:1 'money.proto' 'the import is not in the bundle'] false
RatchetRelay\Exception\SchemaCompileException: money.proto: the root message is not in the root file: shop.v1.Order ['money.proto' 0:0 'shop.v1.Order' 'the root message is not in the root file'] false
RatchetRelay\Exception\SchemaCompileException: o.proto:2:27: expected ';' ['o.proto' 2:27 '' 'expected \';\''] false
RatchetRelay\Exception\SchemaCompileException: o.proto:2:13: no type has this name: Missing ['o.proto' 2:13 'Missing' 'no type has this name'] false
RatchetRelay\Exception\SchemaCompileException: o.proto:2:27: two fields have the same number: b ['o.proto' 2:27 'b' 'two fields have the same number'] false
RatchetRelay\Exception\SchemaCompileException: o.proto:1:10: proto2 is not supported ['o.proto' 1:10 '' 'proto2 is not supported'] false
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compile(): Argument #2 ($files) must have 1 to 32 files
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compile(): Argument #1 ($rootMessage) must have 1 to 255 bytes
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compile(): Argument #2 ($files) must map file names to texts: a name that is a number, as "1", cannot be a key of a PHP array
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compile(): Argument #2 ($files) must map file names to texts
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compile(): Argument #2 ($files) must have 1 to 32 files
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compile(): Argument #2 ($files) must be a bundle within the limits of the extension: 32 files, 262144 bytes in all
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileFiles(): Argument #2 ($paths) has the file DIR/none.proto, which cannot be read
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileFiles(): Argument #2 ($paths) has two files named order.proto
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileFiles(): Argument #2 ($paths) must hold paths of files
Error: Call to private RatchetRelay\Extension\Protobuf\CompiledSchema::__construct() from global scope
Error: Trying to clone an uncloneable object of class RatchetRelay\Extension\Protobuf\CompiledSchema
Exception: Serialization of 'RatchetRelay\Extension\Protobuf\CompiledSchema' is not allowed
int(2)
enum(RatchetRelay\Extension\Protobuf\SchemaState::Deprecated)
int(2)
enum(RatchetRelay\Extension\Protobuf\SchemaState::Active)
string(13) "shop.v1.Order"
array(2) {
  [0]=>
  string(11) "order.proto"
  [1]=>
  string(11) "money.proto"
}
enum(RatchetRelay\Extension\Protobuf\ViolationCode::Range)
int(3)
array(2) {
  [0]=>
  int(1)
  [1]=>
  int(2)
}
int(40)
string(4) "text"
array(3) {
  [0]=>
  string(6) "Active"
  [1]=>
  string(10) "Deprecated"
  [2]=>
  string(7) "Retired"
}
int(10)
int(1)
int(2)
int(3)
int(4)
int(5)
int(6)
int(7)
string(3) "s.O"
array(2) {
  [0]=>
  int(1)
  [1]=>
  int(2)
}
array(0) {
}
NULL
NULL
string(25) "unknown field 3, offset 1"
string(25) "unknown field 2, offset 1"
1,2,3
no error
RatchetRelay\Exception\SchemaCompileException: version 3 is not compatible with the versions before it: the type of a field changed, number 1 in s.O [NULL 0:0 's.O' 'the type of a field changed'] false
RatchetRelay\Exception\SchemaCompileException: version 3 is not compatible with the versions before it: a number of an earlier version is neither used nor reserved, number 2 in s.O [NULL 0:0 's.O' 'a number of an earlier version is neither used nor reserved'] false
RatchetRelay\Exception\SchemaCompileException: version 3 is not compatible with the versions before it: a field changed between singular and repeated, number 1 in s.O [NULL 0:0 's.O' 'a field changed between singular and repeated'] false
RatchetRelay\Exception\SchemaCompileException: o.proto:3:40: expected ';' ['o.proto' 3:40 '' 'expected \';\''] false
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileVersions(): Argument #1 ($schemas) has version 1 twice
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileVersions(): Argument #1 ($schemas) must have 1 to 16 versions that are active or deprecated, 0 found
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileVersions(): Argument #1 ($schemas) must have 1 to 272 versions
TypeError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileVersions(): Argument #1 ($schemas) must hold only RatchetRelay\Extension\Protobuf\ProtobufSchema objects, string found
ValueError: RatchetRelay\Extension\Protobuf\CompiledSchema::compileVersions(): Argument #1 ($schemas) must have 1 to 16 versions that are active or deprecated, 17 found
bool(true)
string(7) "refused"
string(11) "rr_protobuf"
string(8) "register"
int(3)
string(3) "why"
bool(false)
bool(true)
bool(true)
bool(false)
string(7) "a.proto"
int(3)
int(9)
string(4) "Name"
string(6) "reason"
bool(false)
bool(true)
NULL
int(1)
int(1)
int(1)
array(1) {
  [0]=>
  int(1)
}
bool(true)
string(56) "RatchetRelay\Extension\Protobuf\ProtobufSchemasInterface"
