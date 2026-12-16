# Ratchet PHP Extension

[![CI](https://github.com/ratchet-relay/ratchet-php-extension/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/ratchet-relay/ratchet-php-extension/actions/workflows/ci.yml?query=branch%3Amain)
[![Ratchet server compatibility](https://github.com/ratchet-relay/ratchet-php-extension/actions/workflows/server-compatibility.yml/badge.svg)](https://github.com/ratchet-relay/ratchet-php-extension/actions/workflows/server-compatibility.yml)

The PHP client for [Ratchet Server](https://github.com/ratchet-relay/ratchet-server). It is a C
extension named `ratchet` that wraps `librr_client`, the server's own client library, and speaks
the Ratchet wire protocol over TLS 1.3 with a client certificate.

- PHP 8.3 to 8.6, thread-safe or not. Linux and macOS; not Windows.
- Classes only, in the `RatchetRelay` namespace. The extension adds no functions.
- Publish and consume messages. Administer topics, ACL rules, extension calls and the cluster.
- Persistent connections: a PHP worker keeps its connection between requests.
- Interfaces for every service, so code that uses the client can be tested with fakes.

Not built yet: transactions and message keys. The API may still change before 1.0,
and so may `librr_client`: build the extension and the library from matching versions.

## What you need

A running Ratchet Server, and `librr_client` from the same server on the machine that builds and
runs PHP. `librr_client` needs OpenSSL 3.5 or later. The [protobuf schema classes](#protobuf-schemas)
are optional and also need `librr_protobuf` from that server.

The client always uses TLS 1.3 with a client certificate, so it needs:

- the address of one or more nodes (`host:port`). Any node can answer, because redirects find the
  right one;
- a client certificate and its key, as PEM files;
- the CA certificate that signed the servers' certificates, as a PEM file;
- the SPIFFE identity the servers must present, for example `spiffe://example.org/node/*`.

The server's `rr_certgen` tool makes the certificates.

The server denies by default. The certificate's identity is its SPIFFE ID, and ACL rules give that
identity rights on topics: publish to send, consume to subscribe, admin to create, update and delete
topics, monitor to read health and the node list.

## Install

Build the server first, so that `librr_client` exists:

```sh
git clone https://github.com/ratchet-relay/ratchet-server
cmake -S ratchet-server -B ratchet-server/build -DCMAKE_BUILD_TYPE=Release
cmake --build ratchet-server/build --target rr_client
```

Then build the extension. `--with-ratchet` takes a built ratchet-server source folder, or the
prefix of an installed `librr_client`:

```sh
phpize
./configure --with-ratchet=/path/to/ratchet-server
make
make install
```

`--with-ratchet` with no folder asks pkg-config first: `cmake --install` of the server puts
`librr_client.pc` and `librr_protobuf.pc` in `<libdir>/pkgconfig`. Set `PKG_CONFIG_PATH` when
that folder is not one pkg-config searches. Without pkg-config, or when it does not know
`librr_client`, `./configure` looks in `/usr/local`, `/usr`, `/opt/homebrew` and `/opt/local`.

Add `extension=ratchet` to `php.ini`.

`php --ri ratchet` shows the version of the `librr_client` headers the extension was built
against and of the library it loaded. The two must be the same: the library's API changes from
one version to the next until the wire format is frozen, so PHP refuses to load the extension
next to a library of another version. Rebuild the extension after upgrading `librr_client`.

[PIE](https://github.com/php/pie) can build and install the extension too. The package is
[`ratchetrelay/ratchet-client`](https://packagist.org/packages/ratchetrelay/ratchet-client) on
Packagist. There is no release yet, only the development version, so ask for it by name:

```sh
pie install 'ratchetrelay/ratchet-client:*@dev' --with-ratchet=/path/to/ratchet-server
```

PIE does not install `librr_client` or `librr_protobuf`.

The extension needs a ratchet-server at least as new as these commits. The version of
`librr_client` does not show them yet:

- `librr_client` and `rrd` at
  [2459857](https://github.com/ratchet-relay/ratchet-server/commit/2459857) or later. From that
  commit the server's hello is 40 bytes, and a library and a server on either side of it refuse
  each other's hello, so an extension built on the new library cannot connect to an older
  server, and an older extension cannot connect to a new one. Upgrade the servers and the
  extension together, and build the extension against the `librr_client` of the servers it talks
  to. `./configure` stops with an error for a library older than
  [6da5263](https://github.com/ratchet-relay/ratchet-server/commit/6da5263), where `rrc_sample`
  returned headers.
- `rrd` at [9fe9e03](https://github.com/ratchet-relay/ratchet-server/commit/9fe9e03) or later for
  `IncomingMessage::isRedelivered()`. An older server never sets the flag, so it is always false.

For the protobuf schema classes, also build the server target `rr_protobuf_lib` and add
`--enable-ratchet-protobuf` to `./configure` or to `pie install`.

## Example

```php
<?php
use RatchetRelay\Client;
use RatchetRelay\TlsConfig;
use RatchetRelay\Messaging\OutgoingMessage;
use RatchetRelay\Messaging\MessageId;
use RatchetRelay\Messaging\PublishResult;

$client = new Client(
    nodes: ['rr1.example.org:7443', 'rr2.example.org:7443'],
    tls: new TlsConfig('/etc/ratchet/client.pem', '/etc/ratchet/client.key', '/etc/ratchet/ca.pem'),
    serverIdentity: 'spiffe://example.org/node/*',
);

// The id is the idempotency key: the same message sent twice is stored once.
$result = $client->send('orders', new OutgoingMessage(MessageId::fromParts('order-1001'), '{"total": 42}'));

if ($result === PublishResult::Duplicate) {
    // The topic already held this message.
}
```

`send()` waits until the server has committed the message.

A message can carry up to 8 headers, name => value, which travel beside its value:

```php
<?php
$message = new OutgoingMessage(MessageId::fromParts('order-1001'), '{"total": 42}', [
    'trace-id' => '4bf92f3577b34da6',
    'content-type' => 'application/json',
]);
```

- A name is 1 to 32 bytes of letters, digits, `.`, `_` and `-`. Names that start with `rr.`, in
  any case, are kept for the broker. A value is a string of any bytes, at most 512.
- Names compare without case, so two names may not differ only in case: `Trace-Id` repeats
  `trace-id`. Write names in lower case: the server keeps and delivers them as sent.
- Headers keep their order. A name of digits alone, such as `'42'`, is an int key, as PHP makes
  it; it is sent as the name `42`.
- Header bytes do not count against the topic's maximum message size.
- A header that breaks these rules throws a `ValueError` (a `TypeError` for a value that is not
  a string) when the `OutgoingMessage` is made, so nothing is sent.

### Consuming

```php
<?php
use RatchetRelay\Messaging\SubscribeOptions;

$sub = $client->subscribe('orders', 'billing', new SubscribeOptions(batchMaxMessages: 500));

$running = true;

pcntl_async_signals(true);
pcntl_signal(SIGTERM, function () use (&$running) {
    $running = false;
});

while ($running) {
    $batch = $sub->take(timeoutMs: 5000);   // null when no batch came in time

    if ($batch === null) {
        continue;
    }

    foreach ($batch->messages() as $message) {
        handle($message->messageId(), $message->value(), $message->header('trace-id'));
    }

    $batch->ack();
}

$sub->close();
```

The server keeps the place of each subscription name: a subscription opened again resumes after
its last ack. Of the consumers of one name, one is active and the others stand by, and one of them
takes over when the active one goes. `SubscribeOptions` sets the batch sizes and, for a name with
no place yet, where it starts (`StartPosition::Resume`, `Earliest` or `Latest`).
`$sub->seek(SeekPosition::earliest())`, `latest()`, `sequence($n)` or `time($dateTime)` moves the
subscription.

- `take()` waits in steps of at most one second, so pcntl signal handlers and the time limit run
  while it waits. After a signal handler has run, `take()` returns null, so the loop can check its
  flag. `take()` with no timeout waits until a batch comes or a handler runs.
- When the connection is lost, or the node stops, `take()` opens the subscription again by itself,
  from the last ack, so the messages after the ack come again. Handle messages idempotently, by
  `messageId()` or `sequence()`. While a group elects a leader, `take()` returns null at its
  timeout and the next call goes on trying. Only an end that can never be undone throws
  `SubscriptionEndedException`: the topic was dropped, the consume right was revoked, or retention
  deleted the place while the subscription was away.
- The extension answers the server's pings only while `take()` waits. A worker that spends more
  than three keepalive periods of the server (`client_keepalive_ms`, 30 seconds by default) on one
  batch loses the connection: the next `take()` opens the subscription again, and the messages of
  that batch come again.
- `seek()` is absolute, so it is safe to repeat. A seek on a lost connection, or on a node that
  stops, opens the subscription again and seeks once more. A seek that the node answers with `Busy`
  (it holds another request that waits for its log entry, such as another seek) is tried again
  after a short pause. Both happen within the `timeoutMs` of the client. Here the extension differs
  from the Java SDK, which throws `Busy` from a seek.
- A subscription has a connection of its own, which is never persistent: it ends with `close()`, or
  when the subscription and its batches are gone. Consuming is meant for long-running CLI workers;
  in FPM a subscription ends with the request.
- Each batch is copied into PHP, so it stays valid after the next `take()`. Message keys are not
  delivered yet, nor transactions.
- `$message->headers()` returns the headers of a message, name => value, in the order they were
  sent. `$message->header($name)` returns the value of one header, or null. Names compare without
  case: `header('Trace-Id')` finds `trace-id`.

### Administration

```php
<?php
use RatchetRelay\Admin\AclAction;
use RatchetRelay\Admin\AclChange;
use RatchetRelay\Admin\Retention;
use RatchetRelay\Admin\TopicChange;
use RatchetRelay\Admin\TopicOptions;

$admin = $client->admin();

$topic = $admin->topics()->create('orders', new TopicOptions(
    partitions: 1,
    retention: Retention::ofMillis(7 * 86_400_000),
));

// A preview changes nothing and says what the change would remove.
$impact = $admin->topics()->previewUpdate(new TopicChange($topic, retention: Retention::ofMillis(3_600_000)));

$acls = $admin->acls();
$acls->change((new AclChange($acls->list()))
    ->grant('spiffe://example.org/billing', 'orders', AclAction::Publish, AclAction::Consume));
```

Each of these calls can be refused as busy for a moment after the one before it: see
[Busy, NoLeader and Stopping](#busy-noleader-and-stopping).

A change carries the version it was read at. When the topic or the ACL table changed in between,
the call throws `StaleVersionException`: read again and retry.

### Cluster

```php
<?php
use RatchetRelay\Cluster\ClusterFounder;
use RatchetRelay\Cluster\WaitFor;
use RatchetRelay\NodeAddress;

// Found a cluster from servers that run with server_role = clustered and wait to be founded.
$founder = new ClusterFounder(['rr1.example.org:7443', 'rr2.example.org:7443', 'rr3.example.org:7443'], $tls, 'spiffe://example.org/node/*');
$members = $founder->found();

$cluster = $client->cluster();

foreach ($cluster->nodes()->list() as $node) {
    echo $node->address(), ' ', $node->health()->state()->name, "\n";
}

$cluster->nodes()->add(new NodeAddress('rr4.example.org', 7443), WaitFor::Voter);
$cluster->groups()->transferLeader('default', new NodeAddress('rr2.example.org', 7443));
$cluster->settings()->setMaxGroups(32);
```

A node's health is `Ok`, `Degraded`, `Unhealthy` or `Unknown`. `Degraded` does not mean down: with
the reason `GroupNotOpen`, a data group that lists the node is not open on it, and the node serves
its other groups. `$cluster->groups()->list()` shows which group: the group is degraded, and
`isGroupNotOpen()` is true on that member.
With the reason `LogFull`, the log of a data group on the node found its disk full: the node is
`Degraded`, hands the lead of that group to another node, and answers writes to it with `Busy`
until space is freed in its `txlog_dir`, then resumes by itself. A node older than ratchet-server
1897c7c never reports it.

A change (adding, promoting or removing a node, a setting, a leader transfer) returns when the
cluster shows it, and waits up to `$timeoutMs` for that, 60 seconds unless you say otherwise. When
the time is over first it throws `ChangePendingException`: the leader accepted the change and it
may still happen, so read the state before you try again. In a web request, pass a timeout that
fits the request.

"The cluster shows it" means the leader does. The change is sent to the leader, the client stays
connected to it, and the wait reads from it: a read on the same client after the call shows the
change. Every other node takes the change a moment later. A read that another node answers, on
another client, in the next web request, or on the same client after it connected again, can still
show the old state for a moment. Nothing is lost then: the read is early. Code that acts on a
change reads on the client that made it, or reads again until it sees the change.

A founding cannot be undone once a node saved the member list: `FoundingIncompleteException` names
the nodes whose data folders must be wiped before you found again.

### Protobuf schemas

A topic with the `rr_protobuf` extension accepts only messages that are valid for a schema of the
topic.

The classes `ProtobufSchemas` and `CompiledSchema` use `librr_protobuf` and are built only with
`--enable-ratchet-protobuf`. Without it the extension needs `librr_client` alone,
`extensions()->protobuf()` throws an `\Error`, and `class_exists(CompiledSchema::class)` is false.
The interface, the values and the exceptions are in every build, so code that takes
`ProtobufSchemasInterface` and its tests with a fake work either way.

```php
<?php
use RatchetRelay\Admin\TopicOptions;
use RatchetRelay\Extension\Protobuf\CompiledSchema;

$files = ['order.proto' => file_get_contents('order.proto')];

// Without a server: does the schema compile, and is this message valid for it?
$schema = CompiledSchema::compile('shop.v1.Order', $files);
$violation = $schema->validate($bytes);   // null when the message is valid

$client->admin()->topics()->create('orders', new TopicOptions(extensions: ['rr_protobuf']));

$schemas = $client->admin()->extensions()->protobuf();
$version = $schemas->register('orders', 'shop.v1.Order', $files);

foreach ($schemas->list('orders') as $v) {
    echo $v->version(), ' ', $v->state()->name, "\n";
}

$schemas->deprecate('orders', $version);
```

The first file is the one that declares the root message; the others are what it imports.
`registerFiles()` and `compileFiles()` read the files from disk and name them by their base name.

`CompiledSchema` uses the compiler and the validator of the extension itself, so it says what the
server will say. A schema that does not compile throws `SchemaCompileException` with the file, the
line and the column.

`compile()` makes one version. The server accepts a message that is valid for any version of the
topic that is active or deprecated, and there are two ways to get that:

```php
// Read the accepted versions of the topic and compile them as the server does.
$accepted = $schemas->compileAccepted('orders');   // null when the topic has no schema
$violation = $accepted?->validate($bytes);

// Without a server: would a new version be compatible with the ones a topic has?
CompiledSchema::compileVersions([...$existing, $candidate]);   // throws when it is not
```

`compileAccepted()` is as the topic was when it was read: read it again after a version is
registered or retired.

## Errors

| Exception | When |
|---|---|
| `\ValueError`, `\TypeError` | An argument is not valid. |
| `\Error` | The client is closed. |
| `RatchetRelay\Exception\ConnectionException` | No connection, or no reply: the outcome is unknown. |
| `RatchetRelay\Exception\TlsException` | TLS failed, or the server's identity did not match. |
| `RatchetRelay\Exception\ServerException` | The server refused. `errorCode` says why; `isRetryable()` says whether to try again. |
| `RatchetRelay\Exception\RejectedException` | An extension of the topic refused the message. |
| `RatchetRelay\Exception\SubscriptionEndedException` | A subscription was closed, or the server ended it for good. `errorCode` says why. |
| `RatchetRelay\Exception\StaleVersionException` | The topic or the ACL table changed since it was read. |
| `RatchetRelay\Exception\ExtensionCommandException` | The protobuf extension refused a schema call. `commandCode` and `text` say why. |
| `RatchetRelay\Exception\SchemaCompileException` | A schema did not compile in `CompiledSchema`. |
| `RatchetRelay\Exception\ChangePendingException` | A cluster change was accepted but did not show in time. |
| `RatchetRelay\Exception\FoundingIncompleteException` | A founding failed after some nodes saved the member list. |
| `RatchetRelay\Exception\LeaderTransferFailedException` | A leader transfer ended with another leader. |
| `RatchetRelay\Exception\NodeHoldsMemberListException` | A node to add already holds a member list: wipe its data folder. |

All of the `RatchetRelay\Exception` classes extend `RatchetException`.

### Busy, NoLeader and Stopping

Three answers mean that the node did not take the request: `Busy`, for a moment right after a
change of topics or ACL rules; `NoLeader`, while a group elects a leader; and `Stopping`, from a
node that shuts down. The server did nothing then, so the same call can be made again, also a
create, an update, a delete or a send. The extension sends each request once and does not wait or
retry by itself, not even through an election: it throws `ServerException` with `isRetryable()`
true, and the caller chooses how long to keep trying. Code that makes one call right after another,
like the administration example above, needs a retry:

```php
<?php
use RatchetRelay\Exception\ServerException;

function retry(callable $call, int $attempts = 20): mixed
{
    for ($i = 1; ; $i++) {
        try {
            return $call();
        } catch (ServerException $e) {
            if (!$e->isRetryable() || $i === $attempts) {
                throw $e;
            }

            usleep(50_000 * $i);
        }
    }
}

$topic = retry(fn() => $admin->topics()->create('orders'));
```

A node can also stay busy for one group: a node that should serve the group of a topic, but does
not have that group open and has no other node to send the request to, answers `Busy` until an
admin repairs it. A node whose log disk is full (the health reason `LogFull`) answers writes to
that group with `Busy` until space is freed. So after `Busy` on `send()`, `sample()`, `previewUpdate()` or `previewDelete()`,
the client closes its connection, and the next request connects again, starting at the node after
that one in the list of nodes. A retry like the one above then reaches another node. `Stopping`
does the same after any request. Give the client more than one node, so that it has another one
to go to.

A subscription is the exception: it is state the extension holds, and opening it again is always
safe. So `take()` rides out a lost connection, `Stopping`, `NoLeader` and `Busy` by itself, within
its timeout, and `seek()` rides out a lost connection, `Stopping` and `Busy` within the timeout of
the client, as described in [Consuming](#consuming).

## Connections

With `persistent: true` (the default) a client takes its connection from a pool that the PHP
process keeps, and gives it back when the client is closed or goes away. Clients with the same
nodes, TLS files, server identity and `maxRedirects` share the pool; a connection taken from it
uses the `timeoutMs` of the client that takes it. The pool is per process, and per thread in a
thread-safe build.

| ini entry | Default | Meaning |
|---|---|---|
| `ratchet.persistent` | `1` | `0` turns persistent connections off for every client. |
| `ratchet.max_persistent` | `-1` | The most idle connections a process keeps. `-1` is no limit. |

Both can be set only in `php.ini`.

The server closes a connection that stays silent, and the extension runs no background thread to
keep one alive. `send()` connects again and sends once more when a kept connection turns out to be
closed, which is safe because of the message id. Administration calls are never sent twice: a
connection that was idle is checked first.

A subscription never uses the pool: see [Consuming](#consuming).

## Testing your code

Type-hint the interfaces (`ClientInterface`, `Admin\AdminInterface`, `Admin\TopicsInterface`,
`Admin\AclsInterface`, `Admin\ExtensionsInterface`, `Cluster\ClusterInterface`,
`Cluster\NodesInterface`, `Cluster\DataGroupsInterface`, `Cluster\SettingsInterface`,
`Extension\Protobuf\ProtobufSchemasInterface`) rather than
the final classes, and pass a fake in a test. The values a service returns, such as `Admin\TopicInfo` and `Admin\AclTable`, have
public constructors so that a fake can make them. `tests/admin_values.phpt` has a complete fake.
`Messaging\Subscription`, `Batch` and `IncomingMessage` have no public constructor, so a fake
`ClientInterface::subscribe()` cannot return a subscription yet.

## Developing

`scripts/local-rrd.sh` starts a single-node server from a built ratchet-server folder, with new
certificates, and prints the settings the tests read:

```sh
eval "$(scripts/local-rrd.sh start /path/to/ratchet-server /tmp/rrd)"
make test
scripts/local-rrd.sh stop /tmp/rrd
```

It needs `rrd`, `rr_topic` and `rr_acl` built in that folder, and for the protobuf tests the
targets `rr_protobuf_lib` and `rr_protobuf` and an extension built with
`--enable-ratchet-protobuf`. Each kind of build skips the two tests that are for the other. Without a server the tests that need
one are skipped.

The tests of subscriptions need the `pcntl` extension, and `rr_certgen` in the server folder for a
second client certificate. The script has the server look for messages past retention every
second, so that a test can see retention delete messages.

`tests/cluster_found.phpt` founds a cluster of its own: it starts five more servers in the same
work folder with `scripts/local-rrd.sh nodes` and stops them when it is done.

`ratchet.stub.php` is the source of the API. After a change to it, regenerate `ratchet_arginfo.h`
with the newest supported PHP:

```sh
php "$(php-config --prefix)/lib/php/build/gen_stub.php" -f ratchet.stub.php
```

CI builds and tests every supported PHP version against the server commit in
`.github/ratchet-server.ref`, installs the extension with PIE, with and without
`--enable-ratchet-protobuf`, and builds it once against a prefix that only pkg-config knows.

## License

Apache License 2.0. See [LICENSE](LICENSE) and [NOTICE](NOTICE).
