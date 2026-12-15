<?php
/*
 * A TCP relay between a client and a node, that a test can cut. It passes the bytes on as they
 * are, so the TLS session is the client's with the node.
 *
 *   php -n relay.inc HOST:PORT
 *
 * It prints its port on a line of its own, then reads commands from its standard input, one per
 * line, and answers each with "ok" on a line of its own:
 *
 *   cut              close every connection that is open now, as a lost network would
 *   to HOST:PORT     send the connections that come from now on to another node
 *   down             stop listening: a connect is refused, as by a node that is not running
 *   up               listen again, on the same port
 *
 * It ends when its standard input closes.
 */

$target = $argv[1];
$server = stream_socket_server('tcp://127.0.0.1:0', $errno, $error);

if ($server === false) {
    fwrite(STDERR, "cannot listen: $error\n");
    exit(1);
}

$address = stream_socket_get_name($server, false);

echo explode(':', $address)[1], "\n";
fflush(STDOUT);

/* Each connection of a client and its connection to the node: the key of one is the other. */
$peers = [];
$streams = [];
$input = '';

function close_pair(int $id): void
{
    global $peers, $streams;

    $other = $peers[$id] ?? null;

    foreach ([$id, $other] as $k) {
        if ($k !== null && isset($streams[$k])) {
            fclose($streams[$k]);
            unset($streams[$k], $peers[$k]);
        }
    }
}

for (;;) {
    $read = array_merge($server !== null ? [$server, STDIN] : [STDIN], array_values($streams));
    $write = $except = null;

    if (stream_select($read, $write, $except, null) === false) {
        exit(1);
    }

    foreach ($read as $stream) {
        if ($stream === STDIN) {
            $data = fread(STDIN, 8192);

            if ($data === '' || $data === false) {
                exit(0);
            }

            $input .= $data;

            while (($nl = strpos($input, "\n")) !== false) {
                $line = trim(substr($input, 0, $nl));
                $input = substr($input, $nl + 1);

                if ($line === 'cut') {
                    foreach (array_keys($streams) as $id) {
                        close_pair($id);
                    }
                } elseif (str_starts_with($line, 'to ')) {
                    $target = substr($line, 3);
                } elseif ($line === 'down' && $server !== null) {
                    fclose($server);
                    $server = null;
                } elseif ($line === 'up' && $server === null) {
                    $server = stream_socket_server("tcp://$address", $errno, $error);

                    if ($server === false) {
                        fwrite(STDERR, "cannot listen again: $error\n");
                        exit(1);
                    }
                }

                echo "ok\n";
                fflush(STDOUT);
            }
        } elseif ($stream === $server) {
            $client = @stream_socket_accept($server, 5);

            if ($client === false) {
                continue;
            }

            $node = @stream_socket_client("tcp://$target", $errno, $error, 5);

            if ($node === false) {
                fclose($client);
                continue;
            }

            $streams[(int) $client] = $client;
            $streams[(int) $node] = $node;
            $peers[(int) $client] = (int) $node;
            $peers[(int) $node] = (int) $client;
        } elseif (isset($streams[(int) $stream])) {
            $id = (int) $stream;
            $data = fread($stream, 65536);

            if ($data === '' || $data === false) {
                close_pair($id);
                continue;
            }

            $to = $streams[$peers[$id]];

            for ($done = 0; $done < strlen($data); $done += $n) {
                $n = fwrite($to, substr($data, $done));

                if ($n === false || $n === 0) {
                    close_pair($id);
                    break;
                }
            }
        }
    }
}
