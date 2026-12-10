<?php
/* Helpers for the tests that need a server: see scripts/local-rrd.sh. */

function ratchet_test_skip(): void
{
    if (!extension_loaded('ratchet')) {
        die('skip the ratchet extension is not loaded');
    }
    if (getenv('RATCHET_TEST_NODE') === false) {
        die('skip no server: eval "$(scripts/local-rrd.sh start SERVER_DIR WORK_DIR)"');
    }
}

function ratchet_test_tls(): RatchetRelay\TlsConfig
{
    return new RatchetRelay\TlsConfig(
        getenv('RATCHET_TEST_CERT'),
        getenv('RATCHET_TEST_KEY'),
        getenv('RATCHET_TEST_CA'),
    );
}

function ratchet_test_client(bool $persistent = true): RatchetRelay\Client
{
    return new RatchetRelay\Client(
        nodes: [getenv('RATCHET_TEST_NODE')],
        tls: ratchet_test_tls(),
        serverIdentity: getenv('RATCHET_TEST_SERVER_ID'),
        persistent: $persistent,
    );
}

function ratchet_test_message(string $value): RatchetRelay\Messaging\Message
{
    return new RatchetRelay\Messaging\Message(RatchetRelay\Messaging\MessageId::random(), $value);
}

/*
 * Run a call, again while the server answers that it is busy. A server that is busy changed
 * nothing, and it is busy for a moment after each change of its topics or ACL rules.
 */
function ratchet_test_busy(callable $call): mixed
{
    for ($i = 0; ; $i++) {
        try {
            return $call();
        } catch (RatchetRelay\Exception\ServerException $e) {
            if ($e->errorCode() !== RatchetRelay\Exception\ErrorCode::Busy || $i === 100) {
                throw $e;
            }

            usleep(50000);
        }
    }
}

/* Run a call, again while it fails with an exception that says a retry may help. */
function ratchet_test_retryable(callable $call): mixed
{
    for ($i = 0; ; $i++) {
        try {
            return $call();
        } catch (RatchetRelay\Exception\RatchetException $e) {
            if (!$e->isRetryable() || $i === 200) {
                throw $e;
            }

            usleep(50000);
        }
    }
}

/* Skip a test that needs nodes of its own: they are started with scripts/local-rrd.sh nodes. */
function ratchet_test_skip_nodes(): void
{
    ratchet_test_skip();

    if (getenv('RATCHET_TEST_WORK_DIR') === false) {
        die('skip no work folder: eval "$(scripts/local-rrd.sh start SERVER_DIR WORK_DIR)"');
    }
}

/**
 * Start servers that wait to be founded as a cluster. Servers of the same name from an earlier
 * run are stopped first.
 *
 * @return array<int, string> one "host:port" per server
 */
function ratchet_test_nodes(string $name, int $count): array
{
    $script = escapeshellarg(dirname(__DIR__) . '/scripts/local-rrd.sh');
    $out = shell_exec($script . ' nodes ' . escapeshellarg(getenv('RATCHET_TEST_WORK_DIR')) . ' '
        . escapeshellarg($name) . ' ' . $count . ' 2>&1');
    $nodes = array_values(array_filter(explode("\n", (string) $out)));

    if (count($nodes) !== $count || preg_grep('/^127\\.0\\.0\\.1:\\d+$/', $nodes, PREG_GREP_INVERT)) {
        throw new RuntimeException("cannot start $count nodes: $out");
    }

    return $nodes;
}

/* Stop the servers of ratchet_test_nodes and remove their folder. */
function ratchet_test_nodes_stop(string $name): void
{
    $work = getenv('RATCHET_TEST_WORK_DIR');

    if ($work !== false) {
        shell_exec(escapeshellarg(dirname(__DIR__) . '/scripts/local-rrd.sh') . ' stop '
            . escapeshellarg($work) . ' ' . escapeshellarg($name) . ' 2>&1');
    }
}
