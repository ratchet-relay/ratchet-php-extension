--TEST--
Client: arguments are checked before anything connects
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\{Client, NodeAddress, TlsConfig};

$tls = new TlsConfig('client.crt', 'client.key', 'ca.crt');
var_dump($tls->certFile(), $tls->keyFile(), $tls->caFile());
$id = 'spiffe://example.org/node/*';

$bad = [
    fn() => new TlsConfig('', 'k', 'c'),
    fn() => new TlsConfig('c', "k\0", 'c'),
    fn() => new Client([], $tls, $id),
    fn() => new Client(['node1'], $tls, $id),
    fn() => new Client(['node1:7443', 7443], $tls, $id),
    fn() => new Client(['node1:7443'], $tls, ''),
    fn() => new Client(['node1:7443'], $tls, '*'),
    fn() => new Client(['node1:7443'], $tls, 'spiffe://*/node/*'),
    fn() => new Client(['node1:7443'], $tls, $id, timeoutMs: 0),
    fn() => new Client(['node1:7443'], $tls, $id, maxRedirects: 0),
    fn() => new Client([new NodeAddress('127.0.0.1', 1)], $tls, $id, timeoutMs: 2000),
    fn() => (new ReflectionClass(Client::class))->newInstanceWithoutConstructor(),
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
--EXPECT--
string(10) "client.crt"
string(10) "client.key"
string(6) "ca.crt"
ValueError: RatchetRelay\TlsConfig::__construct(): Argument #1 ($certFile) must not be empty
ValueError: RatchetRelay\TlsConfig::__construct(): Argument #2 ($keyFile) must not contain any null bytes
ValueError: RatchetRelay\Client::__construct(): Argument #1 ($nodes) must not be empty
ValueError: RatchetRelay\Client::__construct(): Argument #1 ($nodes) must be "host:port"
TypeError: RatchetRelay\Client::__construct(): Argument #1 ($nodes) must hold only strings and RatchetRelay\NodeAddress objects, int found
ValueError: RatchetRelay\Client::__construct(): Argument #3 ($serverIdentity) must not be empty
ValueError: RatchetRelay\Client::__construct(): Argument #3 ($serverIdentity) must be a SPIFFE ID, or a prefix of one that ends in its only "*"
ValueError: RatchetRelay\Client::__construct(): Argument #3 ($serverIdentity) must be a SPIFFE ID, or a prefix of one that ends in its only "*"
ValueError: RatchetRelay\Client::__construct(): Argument #4 ($timeoutMs) must be from 1 to 4294967295
ValueError: RatchetRelay\Client::__construct(): Argument #5 ($maxRedirects) must be from 1 to 4294967295
RatchetRelay\Exception\ConnectionException: connect: connection failed or closed
ReflectionException: Class RatchetRelay\Client is an internal class marked as final that cannot be instantiated without invoking its constructor
