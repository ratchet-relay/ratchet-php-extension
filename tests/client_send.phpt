--TEST--
Client: send to a server
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
use RatchetRelay\{Client, TlsConfig};
use RatchetRelay\Messaging\{OutgoingMessage, MessageId};

require __DIR__ . '/server.inc';

$topic = getenv('RATCHET_TEST_TOPIC');
$client = ratchet_test_client(persistent: false);

$limits = $client->serverLimits();
var_dump($limits->maxMessageBytes() > 0, $limits->maxFrameBytes() > $limits->maxMessageBytes());
var_dump($limits->transactionMaxBytes() > 0, $limits->transactionMaxMessages() > 0, $limits->transactionTimeoutMs() > 0);
/* The server's default client_max_in_flight: scripts/local-rrd.sh does not set it. */
var_dump($limits->maxInFlight());

$message = ratchet_test_message('hello');
var_dump($client->send($topic, $message));
var_dump($client->send($topic, $message));
var_dump($client->send($topic, ratchet_test_message('')));

$bad = [
    fn() => $client->send('php-no-such-topic', ratchet_test_message('x')),
    fn() => $client->send('other-topic', ratchet_test_message('x')),
    fn() => $client->send('not a topic', ratchet_test_message('x')),
    fn() => $client->send($topic, ratchet_test_message(str_repeat('x', $limits->maxFrameBytes()))),
    fn() => clone $client,
];

foreach ($bad as $f) {
    try {
        $f();
        echo "no error\n";
    } catch (RatchetRelay\Exception\ServerException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' ', $e->errorCode()->name, ' ', $e->rawCode(), ' ', var_export($e->isRetryable(), true), "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

/* The connection is still good after the refusals. */
var_dump($client->send($topic, ratchet_test_message('after')));

$client->close();
$client->close();

try {
    $client->send($topic, ratchet_test_message('closed'));
} catch (Error $e) {
    echo get_class($e), ': ', $e->getMessage(), "\n";
}

$wrong = [
    fn() => new Client([getenv('RATCHET_TEST_NODE')], ratchet_test_tls(), 'spiffe://example.org/other/*', persistent: false),
    fn() => new Client([getenv('RATCHET_TEST_NODE')], new TlsConfig('/no/cert', '/no/key', '/no/ca'), getenv('RATCHET_TEST_SERVER_ID'), persistent: false),
];

foreach ($wrong as $f) {
    try {
        $f();
        echo "no error\n";
    } catch (RatchetRelay\Exception\TlsException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' ', var_export($e->isRetryable(), true), "\n";
    }
}

/* A node that is down is skipped. */
$client = new Client(['127.0.0.1:1', getenv('RATCHET_TEST_NODE')], ratchet_test_tls(), getenv('RATCHET_TEST_SERVER_ID'), persistent: false);
var_dump($client->send($topic, ratchet_test_message('second node')));
?>
--EXPECTF--
bool(true)
bool(true)
bool(true)
bool(true)
bool(true)
int(16)
enum(RatchetRelay\Messaging\PublishResult::Published)
enum(RatchetRelay\Messaging\PublishResult::Duplicate)
enum(RatchetRelay\Messaging\PublishResult::Published)
RatchetRelay\Exception\ServerException: publish to php-no-such-topic: unknown topic (code 11) UnknownTopic 11 false
RatchetRelay\Exception\ServerException: publish to other-topic: denied (code 2) Denied 2 false
ValueError: RatchetRelay\Client::send(): Argument #1 ($topic) must be a valid topic name, and the message must fit in a frame of the server
ValueError: RatchetRelay\Client::send(): Argument #2 ($message) must fit in a frame of the server (%d bytes)
Error: Trying to clone an uncloneable object of class RatchetRelay\Client
enum(RatchetRelay\Messaging\PublishResult::Published)
Error: RatchetRelay\Client is closed
RatchetRelay\Exception\TlsException: connect: the server certificate has another identity than expected false
RatchetRelay\Exception\TlsException: connect: TLS failed (certificate, key, CA or handshake) false
enum(RatchetRelay\Messaging\PublishResult::Published)
