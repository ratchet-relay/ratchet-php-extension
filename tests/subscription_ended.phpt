--TEST--
Subscriptions: the server ends one for good when its topic is dropped (TopicDeleted) or consume is revoked (Denied)
--EXTENSIONS--
ratchet
--SKIPIF--
<?php
require __DIR__ . '/server.inc';
ratchet_test_skip_nodes();
?>
--FILE--
<?php
require __DIR__ . '/server.inc';

use RatchetRelay\Admin\{AclAction, AclChange};
use RatchetRelay\Client;
use RatchetRelay\Exception\{ServerException, SubscriptionEndedException};
use RatchetRelay\Messaging\{Batch, IncomingMessage, SeekPosition};

function attempt(callable $f): void
{
    try {
        $f();
        echo "no error\n";
    } catch (SubscriptionEndedException $e) {
        echo get_class($e), ': ', $e->errorCode()?->name, ', retryable ', var_export($e->isRetryable(), true), "\n";
    } catch (ServerException $e) {
        echo get_class($e), ': ', $e->errorCode()->name, ', retryable ', var_export($e->isRetryable(), true), "\n";
    } catch (Throwable $e) {
        echo get_class($e), ': ', $e->getMessage(), "\n";
    }
}

function show(?Batch $batch): void
{
    echo $batch === null ? 'no batch' : implode(' ', array_map(fn(IncomingMessage $d) => $d->sequence() . '=' . $d->value(), $batch->messages())), "\n";
}

$admin = ratchet_test_client(persistent: false);

echo "the topic is dropped\n";
$topic = ratchet_test_fresh_topic($admin, 'php-sub-dropped');
ratchet_test_publish($admin, $topic, 'a');
$sub = $admin->subscribe($topic, 'dropped');
$batch = $sub->take(5000);
show($batch);
ratchet_test_busy(fn() => $admin->admin()->topics()->delete($topic));
attempt(fn() => $sub->take(5000));
// Every later call throws again, and an ack is quiet.
attempt(fn() => $sub->take(0));
attempt(fn() => $sub->seek(SeekPosition::earliest()));
attempt(fn() => $batch->ack());
$sub->close();
attempt(fn() => $sub->take(0));

echo "consume is revoked\n";
$topic = ratchet_test_fresh_topic($admin, 'php-sub-denied');
ratchet_test_publish($admin, $topic, 'a', 'b');
$who = 'spiffe://example.org/php/sub-reader';
$acls = $admin->admin()->acls();
ratchet_test_busy(fn() => $acls->change((new AclChange($acls->list()))->grant($who, $topic, AclAction::Consume)));

$reader = new Client(
    nodes: [getenv('RATCHET_TEST_NODE')],
    tls: ratchet_test_principal('sub-reader'),
    serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
    persistent: false,
);
$sub = ratchet_test_retryable(fn() => $reader->subscribe($topic, 'denied'));
show($sub->take(5000));
ratchet_test_busy(fn() => $acls->change((new AclChange($acls->list()))->removePrincipal($who)));
attempt(fn() => $sub->take(5000));
attempt(fn() => $sub->take(0));

echo "a subscribe without the right is refused\n";
attempt(fn() => $reader->subscribe($topic, 'denied'));

ratchet_test_busy(fn() => $admin->admin()->topics()->delete($topic));
?>
--EXPECT--
the topic is dropped
1=a
RatchetRelay\Exception\SubscriptionEndedException: TopicDeleted, retryable false
RatchetRelay\Exception\SubscriptionEndedException: TopicDeleted, retryable false
RatchetRelay\Exception\SubscriptionEndedException: TopicDeleted, retryable false
no error
RatchetRelay\Exception\SubscriptionEndedException: , retryable false
consume is revoked
1=a 2=b
RatchetRelay\Exception\SubscriptionEndedException: Denied, retryable false
RatchetRelay\Exception\SubscriptionEndedException: Denied, retryable false
a subscribe without the right is refused
RatchetRelay\Exception\ServerException: Denied, retryable false
