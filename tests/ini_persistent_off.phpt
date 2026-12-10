--TEST--
ratchet.persistent=0 and ratchet.max_persistent keep connections out of the pool
--EXTENSIONS--
ratchet
--INI--
ratchet.max_persistent=1
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

function idle(): string
{
    ob_start();
    (new ReflectionExtension('ratchet'))->info();
    preg_match('/Idle persistent connections => (\d+)/', ob_get_clean(), $m);
    return $m[1];
}

$a = ratchet_test_client();
$b = ratchet_test_client();
unset($a, $b);
echo idle(), "\n";
?>
--EXPECT--
1
