--TEST--
Protobuf: register, list, show, deprecate, retire and purge schemas of a topic
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
if (!class_exists(RatchetRelay\Extension\Protobuf\CompiledSchema::class)) {
    die('skip built without protobuf');
}
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
use RatchetRelay\Admin\TopicOptions;
use RatchetRelay\Exception\{ExtensionCommandException, RejectedException, ServerException};
use RatchetRelay\Extension\Protobuf\{CompiledSchema, ProtobufSchemas, ProtobufSchemasInterface};
use RatchetRelay\Messaging\PublishResult;

require __DIR__ . '/server.inc';

function attempt(callable $f): void
{
    try {
        ratchet_test_retryable($f);
        echo "no error\n";
    } catch (ExtensionCommandException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' [', $e->extension(), ' ', $e->op(), ' ', $e->commandCode(), ' "', $e->text(), '" ', var_export($e->isRetryable(), true), "]\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' ', $e->errorCode()->name, "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

function versions(ProtobufSchemasInterface $schemas, string $topic): string
{
    return implode(' ', array_map(fn($v) => $v->version() . ':' . $v->state()->name, ratchet_test_retryable(fn() => $schemas->list($topic))));
}

$client = ratchet_test_client(persistent: false);
$topics = $client->admin()->topics();
$schemas = $client->admin()->extensions()->protobuf();
var_dump($schemas instanceof ProtobufSchemas);
$topic = 'php-protobuf';

if (ratchet_test_retryable(fn() => $topics->get($topic)) !== null) {
    ratchet_test_retryable(fn() => $topics->delete($topic));
}

var_dump(ratchet_test_retryable(fn() => $topics->create($topic, new TopicOptions(extensions: ['rr_protobuf'])))->extensions());

$v1 = "syntax = \"proto3\";\npackage shop.v1;\nmessage Order { string id = 1; }\n";
$v2 = "syntax = \"proto3\";\npackage shop.v1;\nimport \"money.proto\";\nmessage Order { string id = 1; Money total = 2; }\n";
$money = "syntax = \"proto3\";\npackage shop.v1;\nmessage Money { int64 units = 1; }\n";
$second = ['order.proto' => $v2, 'money.proto' => $money];

/* A topic with no schema. */
var_dump(ratchet_test_retryable(fn() => $schemas->list($topic)), ratchet_test_retryable(fn() => $schemas->get($topic)));
var_dump(ratchet_test_retryable(fn() => $schemas->compileAccepted($topic)));

var_dump(ratchet_test_retryable(fn() => $schemas->register($topic, 'shop.v1.Order', ['order.proto' => $v1])));

/* The second version from files on disk. */
$dir = sys_get_temp_dir() . '/ratchet-pbs-' . getmypid();
mkdir($dir);
file_put_contents("$dir/order.proto", $v2);
file_put_contents("$dir/money.proto", $money);
var_dump(ratchet_test_retryable(fn() => $schemas->registerFiles($topic, 'shop.v1.Order', ["$dir/order.proto", "$dir/money.proto"])));
unlink("$dir/order.proto");
unlink("$dir/money.proto");
rmdir($dir);

echo versions($schemas, $topic), "\n";

$newest = ratchet_test_retryable(fn() => $schemas->get($topic));
var_dump($newest->version(), $newest->state(), $newest->rootMessage(), $newest->files() === $second);
$first = ratchet_test_retryable(fn() => $schemas->get($topic, 1));
var_dump($first->version(), $first->files() === ['order.proto' => $v1]);
var_dump(ratchet_test_retryable(fn() => $schemas->get($topic, 9)));

/* What the server stores compiles here, and says what the server will accept. */
$compiled = CompiledSchema::compile($newest->rootMessage(), $newest->files());
$valid = "\x0a\x02o1\x12\x02\x08\x05";
$invalid = "\x78\x01";
var_dump($compiled->validate($valid), $compiled->validate($invalid)->text());
var_dump(ratchet_test_retryable(fn() => $client->send($topic, ratchet_test_message($valid))) === PublishResult::Published);

try {
    ratchet_test_retryable(fn() => $client->send($topic, ratchet_test_message($invalid)));
    echo "no error\n";
} catch (RejectedException $e) {
    var_dump($e->extension(), $e->text());
}

/* What the topic accepts, read from the server: both versions. */
$accepted = ratchet_test_retryable(fn() => $schemas->compileAccepted($topic));
var_dump($accepted->versions(), $accepted->rootMessage(), $accepted->validate($valid), $accepted->validate($invalid)->code()->name);

/* A version that changes the type of a field is refused, and so is a schema that does not compile. */
attempt(fn() => $schemas->register($topic, 'shop.v1.Order', ['order.proto' => "syntax = \"proto3\";\npackage shop.v1;\nmessage Order { int32 id = 1; }\n"]));
attempt(fn() => $schemas->register($topic, 'shop.v1.Order', ['order.proto' => "syntax = \"proto3\";\nmessage Order { string id = 1 }"]));
attempt(fn() => $schemas->register($topic, 'shop.v1.Nope', $second));

ratchet_test_retryable(fn() => $schemas->deprecate($topic, 1));
ratchet_test_retryable(fn() => $schemas->deprecate($topic, 1));
echo versions($schemas, $topic), "\n";
attempt(fn() => $schemas->purge($topic, 1));
ratchet_test_retryable(fn() => $schemas->retire($topic, 1));
attempt(fn() => $schemas->deprecate($topic, 1));
echo versions($schemas, $topic), "\n";
var_dump(ratchet_test_retryable(fn() => $schemas->get($topic, 1))?->state());
ratchet_test_retryable(fn() => $schemas->purge($topic, 1));
var_dump(ratchet_test_retryable(fn() => $schemas->get($topic, 1)));
echo versions($schemas, $topic), "\n";
attempt(fn() => $schemas->retire($topic, 9));
var_dump(ratchet_test_retryable(fn() => $schemas->compileAccepted($topic))->versions());
ratchet_test_retryable(fn() => $schemas->retire($topic, 2));
var_dump(ratchet_test_retryable(fn() => $schemas->compileAccepted($topic)));
attempt(fn() => $schemas->compileAccepted(''));

/* Arguments. */
attempt(fn() => $schemas->register('', 'shop.v1.Order', $second));
attempt(fn() => $schemas->register($topic, '', $second));
attempt(fn() => $schemas->register($topic, 'shop.v1.Order', []));
attempt(fn() => $schemas->register($topic, 'shop.v1.Order', ['order.proto' => str_repeat(' ', 300000)]));
attempt(fn() => $schemas->registerFiles($topic, 'shop.v1.Order', ['/no/such/ratchet/order.proto']));
attempt(fn() => $schemas->get($topic, 0));
attempt(fn() => $schemas->retire($topic, 4294967296));
attempt(fn() => $schemas->list(str_repeat('t', 256)));

/* A topic without the extension. */
attempt(fn() => $schemas->list(getenv('RATCHET_TEST_TOPIC')));

ratchet_test_retryable(fn() => $topics->delete($topic));
$client->close();
attempt(fn() => $schemas->list($topic));
?>
--EXPECT--
bool(true)
array(1) {
  [0]=>
  string(11) "rr_protobuf"
}
array(0) {
}
NULL
NULL
int(1)
int(2)
1:Active 2:Active
int(2)
enum(RatchetRelay\Extension\Protobuf\SchemaState::Active)
string(13) "shop.v1.Order"
bool(true)
int(1)
bool(true)
NULL
NULL
string(26) "unknown field 15, offset 1"
bool(true)
string(11) "rr_protobuf"
string(26) "unknown field 15, offset 1"
array(2) {
  [0]=>
  int(1)
  [1]=>
  int(2)
}
string(13) "shop.v1.Order"
NULL
string(12) "UnknownField"
RatchetRelay\Exception\ExtensionCommandException: rr_protobuf register on topic php-protobuf: version 3 is not compatible: the type of a field changed, number 1 in shop.v1.Order (code 3) [rr_protobuf register 3 "version 3 is not compatible: the type of a field changed, number 1 in shop.v1.Order" false]
RatchetRelay\Exception\ExtensionCommandException: rr_protobuf register on topic php-protobuf: the schema is refused: expected ';', file 0 line 2 column 31 (code 3) [rr_protobuf register 3 "the schema is refused: expected ';', file 0 line 2 column 31" false]
RatchetRelay\Exception\ExtensionCommandException: rr_protobuf register on topic php-protobuf: the schema is refused: the root message is not in the root file, file 0 line 0 column 0 (code 3) [rr_protobuf register 3 "the schema is refused: the root message is not in the root file, file 0 line 0 column 0" false]
1:Deprecated 2:Active
RatchetRelay\Exception\ExtensionCommandException: rr_protobuf purge on topic php-protobuf: only a retired version can be purged (code 3) [rr_protobuf purge 3 "only a retired version can be purged" false]
RatchetRelay\Exception\ExtensionCommandException: rr_protobuf deprecate on topic php-protobuf: a retired version cannot be restored (code 3) [rr_protobuf deprecate 3 "a retired version cannot be restored" false]
1:Retired 2:Active
enum(RatchetRelay\Extension\Protobuf\SchemaState::Retired)
NULL
1:Retired 2:Active
RatchetRelay\Exception\ExtensionCommandException: rr_protobuf retire on topic php-protobuf: no such version (code 2) [rr_protobuf retire 2 "no such version" false]
array(1) {
  [0]=>
  int(2)
}
NULL
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::compileAccepted(): Argument #1 ($topic) must have 1 to 255 bytes
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::register(): Argument #1 ($topic) must have 1 to 255 bytes
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::register(): Argument #2 ($rootMessage) must have 1 to 255 bytes
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::register(): Argument #3 ($files) must have 1 to 32 files
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::register(): Argument #3 ($files) must be a bundle within the limits of the extension: 32 files, 262144 bytes in all
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::registerFiles(): Argument #3 ($paths) has the file /no/such/ratchet/order.proto, which cannot be read
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::get(): Argument #2 ($version) must be from 1 to 4294967295
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::retire(): Argument #2 ($version) must be from 1 to 4294967295
ValueError: RatchetRelay\Extension\Protobuf\ProtobufSchemas::list(): Argument #1 ($topic) must have 1 to 255 bytes
RatchetRelay\Exception\ServerException: rr_protobuf list on topic php-test: no such extension or op, or it is not enabled on the topic (code 24) ExtUnknownOp
Error: RatchetRelay\Client is closed
