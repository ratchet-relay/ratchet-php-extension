--TEST--
Admin: ACL rules on a server
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip();
?>
--FILE--
<?php
use RatchetRelay\Admin\{AclAction, AclChange};
use RatchetRelay\Exception\ServerException;

require __DIR__ . '/server.inc';

function attempt(callable $f): void
{
    try {
        ratchet_test_busy($f);
        echo "no error\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->getMessage(), ' ', $e->errorCode()->name, "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

function show(RatchetRelay\Admin\AclTable $table): void
{
    foreach ($table->rules() as $rule) {
        echo $rule->principalPattern(), ' ', $rule->topicPattern(), ' ', implode(',', array_map(fn($a) => $a->name, $rule->actions())), "\n";
    }
}

function change(RatchetRelay\Admin\AclsInterface $acls, callable $rows): int
{
    return ratchet_test_busy(fn() => $acls->change($rows(new AclChange($acls->list()))));
}

$acls = ratchet_test_client(persistent: false)->admin()->acls();
$who = 'spiffe://example.org/php/acl-test';

/* Start without rules of the principal. */
if ($acls->list($who)->rules() !== []) {
    change($acls, fn($c) => $c->removePrincipal($who));
}

$table = $acls->list();
var_dump($table->version() > 0, count($table->rules()) > 0);

$version = change($acls, fn($c) => $c
    ->grant($who, 'php-acl-a', AclAction::Publish, AclAction::Consume)
    ->grant($who, 'php-acl-*', AclAction::Admin));
var_dump($version > $table->version());
show($acls->list($who));
var_dump($acls->list($who)->version() === $version);

/* The table changed since $table was read. */
attempt(fn() => $acls->change((new AclChange($table))->removePrincipal($who)));

change($acls, fn($c) => $c->revoke($who, 'php-acl-a', AclAction::Consume));
show($acls->list($who));

attempt(fn() => $acls->change((new AclChange($acls->list()))->revoke($who, 'php-acl-none', AclAction::Publish)));
attempt(fn() => $acls->change(new AclChange($acls->list())));

change($acls, fn($c) => $c->removePrincipal($who));
var_dump($acls->list($who)->rules());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
spiffe://example.org/php/acl-test php-acl-a Publish,Consume
spiffe://example.org/php/acl-test php-acl-* Admin
bool(true)
RatchetRelay\Exception\StaleVersionException: change the ACL rules: the ACL table changed
spiffe://example.org/php/acl-test php-acl-a Publish
spiffe://example.org/php/acl-test php-acl-* Admin
RatchetRelay\Exception\ServerException: change the ACL rules: not found (code 9) NotFound
ValueError: RatchetRelay\Admin\Acls::change(): Argument #1 ($change) must have at least one row
array(0) {
}
