--TEST--
NodeAddress: constructor, parse, text form
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\NodeAddress;

foreach (['node1.example.org:7443', '[::1]:7443', '10.0.0.1:1'] as $text) {
    $a = NodeAddress::parse($text);
    echo $a->host(), ' ', $a->port(), ' ', $a, "\n";
}

$a = new NodeAddress('[fe80::1]', 65535);
echo $a->host(), ' ', $a->port(), ' ', $a, "\n";

$bad = [
    fn() => NodeAddress::parse('node1'),
    fn() => NodeAddress::parse('::1:7443'),
    fn() => NodeAddress::parse('[::1]7443'),
    fn() => NodeAddress::parse('node1:'),
    fn() => NodeAddress::parse('node1:70000'),
    fn() => NodeAddress::parse('node1:0'),
    fn() => NodeAddress::parse('node1:74a3'),
    fn() => NodeAddress::parse(':7443'),
    fn() => new NodeAddress('', 7443),
    fn() => new NodeAddress('a b', 7443),
    fn() => new NodeAddress('[node1]', 7443),
    fn() => new NodeAddress(str_repeat('a', 254), 7443),
    fn() => new NodeAddress('node1', 0),
    fn() => $a->port = 1,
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
node1.example.org 7443 node1.example.org:7443
::1 7443 [::1]:7443
10.0.0.1 1 10.0.0.1:1
fe80::1 65535 [fe80::1]:65535
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must be "host:port"
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must have an IPv6 address in brackets: "[ipv6]:port"
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must be "[ipv6]:port" when it starts with "["
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must have a port from 1 to 65535
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must have a port from 1 to 65535
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must have a port from 1 to 65535
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must have a port from 1 to 65535
ValueError: RatchetRelay\NodeAddress::parse(): Argument #1 ($hostPort) must have a host
ValueError: RatchetRelay\NodeAddress::__construct(): Argument #1 ($host) must have a host
ValueError: RatchetRelay\NodeAddress::__construct(): Argument #1 ($host) has a character that is not allowed in a host
ValueError: RatchetRelay\NodeAddress::__construct(): Argument #1 ($host) has brackets, which are for an IPv6 address
ValueError: RatchetRelay\NodeAddress::__construct(): Argument #1 ($host) must have a host of at most 253 bytes
ValueError: RatchetRelay\NodeAddress::__construct(): Argument #2 ($port) must be from 1 to 65535
Error: Cannot access private property RatchetRelay\NodeAddress::$port
