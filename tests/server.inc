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
            if ($e->errorCode !== RatchetRelay\Exception\ErrorCode::Busy || $i === 100) {
                throw $e;
            }

            usleep(50000);
        }
    }
}
