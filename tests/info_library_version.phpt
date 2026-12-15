--TEST--
phpinfo() shows the librr_client version that is loaded next to the one the extension was built against
--EXTENSIONS--
ratchet
--FILE--
<?php
ob_start();
(new ReflectionExtension('ratchet'))->info();
$info = ob_get_clean();

preg_match('/^librr_client headers => (\d+\.\d+)$/m', $info, $headers);
preg_match('/^librr_client library => (\d+\.\d+)$/m', $info, $library);
var_dump(isset($headers[1]), isset($library[1]));
/* The extension refuses to load a library of another version, so the two are equal. */
var_dump($headers[1] === $library[1]);
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
