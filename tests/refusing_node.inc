<?php
/*
 * A node that refuses every request with one error code: BUSY (6) by default, as a node does that
 * does not have the group of the topic open and has no other node to name, or STOPPING (43), as a
 * node does that stops. It answers the hello as a server does, and holds any number of connections
 * at once.
 *
 *   php -n refusing_node.inc CERT KEY [CODE [MODE [COUNT]]]
 *
 * MODE "hello" refuses the hello too, with CODE. MODE "silent" answers the hello and pings, and
 * never answers a request. MODE "seek" opens any subscription, refuses the first COUNT seeks of
 * all connections with CODE (every one when COUNT is left out) and takes the ones after, ignores
 * acks, and prints "refused" or "moved" on a line for each seek. MODE "health" answers HEALTH with
 * the state Degraded and the reason bits COUNT, and refuses other requests with CODE. MODE
 * "reseek" is MODE "seek" where the first seek is taken and its connection then closed, the second
 * is refused with CODE and the ones after are taken; it prints "subscribed" for each subscribe and
 * "moved, dropped", "refused" or "moved" for each seek.
 *
 * It prints its port on a line of its own, then serves until its standard input closes.
 */

const FRAME_CLIENT_HELLO = 16;
const FRAME_SERVER_HELLO = 17;
const FRAME_ERROR = 18;
const FRAME_SUBSCRIBE = 37;
const FRAME_SUBSCRIBE_OK = 38;
const FRAME_ACK = 41;
const FRAME_SEEK = 42;
const FRAME_SEEK_OK = 43;
const FRAME_HEALTH = 57;
const FRAME_HEALTH_OK = 58;
const FRAME_PING = 44;
const FRAME_PONG = 45;

/* Header: version (1), type (1), reserved (2), group id (4), body length (4), CRC32C (4). */
function frame(int $type, string $body): string
{
    $head = pack('CCvVV', 1, $type, 0, 0, strlen($body));

    return $head . pack('V', hexdec(hash('crc32c', $head . $body))) . $body;
}

function read_exact($conn, int $len): ?string
{
    $data = '';

    while (strlen($data) < $len) {
        $part = fread($conn, $len - strlen($data));

        if ($part === false || $part === '') {
            return null;
        }

        $data .= $part;
    }

    return $data;
}

/* Read one frame and answer it. False when the connection is gone. */
function serve($conn): bool
{
    $head = read_exact($conn, 16);

    if ($head === null) {
        return false;
    }

    $type = ord($head[1]);
    $len = unpack('V', $head, 8)[1];
    $body = $len > 0 ? read_exact($conn, $len) : '';

    if ($body === null) {
        return false;
    }

    if ($type === FRAME_CLIENT_HELLO && MODE === 'hello') {
        $reply = frame(FRAME_ERROR, pack('Vvv', 0, ERROR_CODE, 0));

        return fwrite($conn, $reply) === strlen($reply);
    }

    if ($type !== FRAME_CLIENT_HELLO && $type !== FRAME_PING && MODE === 'silent') {
        return true;
    }

    if (MODE === 'health' && $type === FRAME_HEALTH) {
        // request id, state (1: degraded), reserved (3), reasons
        $reply = frame(FRAME_HEALTH_OK, pack('VCCvV', unpack('V', $body)[1], 1, 0, 0,
            HEALTH_REASONS));

        return fwrite($conn, $reply) === strlen($reply);
    }

    if (MODE === 'reseek' && $type === FRAME_SEEK) {
        $n = $GLOBALS['seeks']++;
        $id = unpack('V', $body)[1];

        echo [0 => "moved, dropped\n", 1 => "refused\n"][$n] ?? "moved\n";
        fflush(STDOUT);

        $reply = $n === 1 ? frame(FRAME_ERROR, pack('Vvv', $id, ERROR_CODE, 0))
            : frame(FRAME_SEEK_OK, pack('VVP', $id, ++$GLOBALS['generation'], 0));

        // After the first seek the connection closes: the client reconnects by itself.
        return fwrite($conn, $reply) === strlen($reply) && $n !== 0;
    }

    if (MODE === 'reseek' && $type === FRAME_SUBSCRIBE) {
        echo "subscribed\n";
        fflush(STDOUT);
    }

    if ((MODE === 'seek' || MODE === 'reseek') && $type === FRAME_ACK) {
        return true;
    }

    if ((MODE === 'seek' || MODE === 'reseek') && $type === FRAME_SUBSCRIBE) {
        // request id, subscription id, generation, cursor, batch max messages, batch max bytes,
        // flags, reserved
        $reply = frame(FRAME_SUBSCRIBE_OK, pack('VVVPVVvv', unpack('V', $body)[1], 1,
            $GLOBALS['generation'], 0, 100, 1 << 20, 0, 0));

        return fwrite($conn, $reply) === strlen($reply);
    }

    if (MODE === 'seek' && $type === FRAME_SEEK) {
        $refuse = SEEK_REFUSALS < 0 || $GLOBALS['seeks']++ < SEEK_REFUSALS;

        echo $refuse ? "refused\n" : "moved\n";
        fflush(STDOUT);

        // A seek starts a new generation: request id, generation, cursor.
        $reply = $refuse ? frame(FRAME_ERROR, pack('Vvv', unpack('V', $body)[1], ERROR_CODE, 0))
            : frame(FRAME_SEEK_OK, pack('VVP', unpack('V', $body)[1], ++$GLOBALS['generation'], 0));

        return fwrite($conn, $reply) === strlen($reply);
    }

    $reply = match ($type) {
        // version 1, capabilities 0, session id, max message, max frame body, transaction max
        // bytes, transaction max messages, transaction timeout ms, max in flight
        FRAME_CLIENT_HELLO => frame(FRAME_SERVER_HELLO,
            pack('vvVPVVVVVV', 1, 0, 0, 1, 1 << 20, 4 << 20, 1 << 20, 1000, 30000, 16)),
        FRAME_PING => frame(FRAME_PONG, $body),
        default => frame(FRAME_ERROR, pack('Vvv', unpack('V', $body)[1], ERROR_CODE, 0)),
    };

    return fwrite($conn, $reply) === strlen($reply);
}

define('ERROR_CODE', (int) ($argv[3] ?? 6));
define('MODE', $argv[4] ?? '');
define('SEEK_REFUSALS', (int) ($argv[5] ?? -1));
define('HEALTH_REASONS', (int) ($argv[5] ?? 0));

$seeks = 0;
$generation = 1;

$context = stream_context_create(['ssl' => [
    'local_cert' => $argv[1],
    'local_pk' => $argv[2],
    'verify_peer' => false,
]]);
$server = stream_socket_server('tls://127.0.0.1:0', $errno, $error,
    STREAM_SERVER_BIND | STREAM_SERVER_LISTEN, $context);

if ($server === false) {
    fwrite(STDERR, "cannot listen: $error\n");
    exit(1);
}

echo explode(':', stream_socket_get_name($server, false))[1], "\n";
fflush(STDOUT);

$conns = [];

for (;;) {
    $read = array_merge([$server, STDIN], $conns);
    $write = $except = null;

    if (stream_select($read, $write, $except, null) === false) {
        exit(1);
    }

    foreach ($read as $stream) {
        if ($stream === STDIN) {
            if (fread(STDIN, 1) === '' && feof(STDIN)) {
                exit(0);
            }
        } elseif ($stream === $server) {
            $conn = @stream_socket_accept($server, 5);

            // The hello can come with the end of the handshake, where the select does not see
            // it: answer it now. A client sends nothing more until it has the reply.
            if ($conn !== false && serve($conn)) {
                $conns[(int) $conn] = $conn;
            }
        } elseif (!serve($stream)) {
            unset($conns[(int) $stream]);
            fclose($stream);
        }
    }
}
