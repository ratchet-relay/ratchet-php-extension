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

function ratchet_test_message(string $value): RatchetRelay\Messaging\OutgoingMessage
{
    return new RatchetRelay\Messaging\OutgoingMessage(RatchetRelay\Messaging\MessageId::random(), $value);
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

/* Delete a topic when it exists, and create it again: a test starts with no message in it. */
function ratchet_test_fresh_topic(RatchetRelay\Client $client, string $name, ?RatchetRelay\Admin\TopicOptions $options = null): string
{
    $topics = $client->admin()->topics();

    try {
        ratchet_test_busy(fn() => $topics->delete($name));
    } catch (RatchetRelay\Exception\ServerException $e) {
        if ($e->errorCode() !== RatchetRelay\Exception\ErrorCode::UnknownTopic) {
            throw $e;
        }
    }

    ratchet_test_busy(fn() => $topics->create($name, $options));

    return $name;
}

/* Publish messages with these values, and return their ids. */
function ratchet_test_publish(RatchetRelay\Client $client, string $topic, string ...$values): array
{
    $ids = [];

    foreach ($values as $value) {
        $message = ratchet_test_message($value);
        ratchet_test_busy(fn() => $client->send($topic, $message));
        $ids[] = $message->id();
    }

    return $ids;
}

/* A process of the tests that serves on a port: tests/relay.inc or tests/refusing_node.inc. */
final class RatchetTestProcess
{
    public readonly string $address;

    private $process;

    private array $pipes = [];

    public function __construct(array $command)
    {
        $this->process = proc_open($command, [0 => ['pipe', 'r'], 1 => ['pipe', 'w']], $this->pipes);
        $this->address = '127.0.0.1:' . trim(fgets($this->pipes[1]));
    }

    /* Send a command to a relay, and wait until it is done. */
    public function command(string $line): void
    {
        fwrite($this->pipes[0], "$line\n");
        fgets($this->pipes[1]);
    }

    public function stop(): void
    {
        if ($this->process !== null) {
            fclose($this->pipes[0]);
            proc_close($this->process);
            $this->process = null;
        }
    }

    public function __destruct()
    {
        $this->stop();
    }
}

/* A relay to a node that the test can cut: see tests/relay.inc. */
function ratchet_test_relay(string $target): RatchetTestProcess
{
    return new RatchetTestProcess([PHP_BINARY, '-n', __DIR__ . '/relay.inc', $target]);
}

/* A fake node that refuses with one code, with the certificate of the server: see refusing_node.inc. */
function ratchet_test_refusing_node(int $code, string $mode = ''): RatchetTestProcess
{
    $tls = getenv('RATCHET_TEST_WORK_DIR') . '/standalone/tls';

    return new RatchetTestProcess([PHP_BINARY, '-n', __DIR__ . '/refusing_node.inc', "$tls/node.crt", "$tls/node.key", (string) $code, $mode]);
}

/*
 * The TLS files of another client, spiffe://example.org/php/NAME, made with rr_certgen and the CA
 * of scripts/local-rrd.sh. The test client is the admin of the server, and the admin may do
 * everything: a test of a refusal needs another principal.
 */
function ratchet_test_principal(string $name): RatchetRelay\TlsConfig
{
    $work = getenv('RATCHET_TEST_WORK_DIR');
    $certgen = trim(file_get_contents("$work/server-dir")) . '/build/tools/rr_certgen';
    $dir = "$work/principals/$name";

    if (!is_file("$dir/$name.crt")) {
        @mkdir($dir, 0700, true);
        $out = shell_exec(implode(' ', array_map('escapeshellarg', [
            $certgen, "--spiffe-id=spiffe://example.org/php/$name", '--generate-key', "--name=$name",
            "--out-dir=$dir", '--days=1', "--ca-cert=$work/tls/clients-ca.pem",
            "--ca-key=$work/ca/clients-ca.key", "--server-ca=$work/tls/nodes-ca.pem", '--force',
        ])) . ' 2>&1');

        if (!is_file("$dir/$name.crt")) {
            throw new RuntimeException("rr_certgen made no certificate: $out");
        }
    }

    return new RatchetRelay\TlsConfig("$dir/$name.crt", "$dir/$name.key", getenv('RATCHET_TEST_CA'));
}
