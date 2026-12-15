#!/bin/sh
# Start or stop Ratchet servers for the tests that need one.
#
#   scripts/local-rrd.sh start SERVER_DIR WORK_DIR   # prints the RATCHET_TEST_* settings
#   scripts/local-rrd.sh nodes WORK_DIR NAME COUNT   # prints one host:port per line
#   scripts/local-rrd.sh stop WORK_DIR [NAME]
#
# SERVER_DIR is a ratchet-server source folder that was built with CMake (build/rrd,
# build/tools/rr_certgen, build/src/cli). WORK_DIR is a new folder for the certificates, the
# configuration and the data.
#
# start runs one standalone server, makes the topic "php-test" and gives the test client every
# right on "php-*". Run the output through eval, then "make test". The servers look for messages
# past retention every second (RATCHET_TEST_RETENTION_CHECK), so that a test can see a cut.
#
# nodes runs COUNT more servers that wait to be founded as a cluster (server_role = clustered, no
# member list yet), in WORK_DIR/NAME, with the certificates that start made. The cluster tests
# call it: each needs nodes of its own, because a founding cannot be undone. Nodes of the same NAME
# from an earlier run are stopped and their folder is removed first. The test client is the admin
# of every server.
#
# stop stops every server that start and nodes ran in WORK_DIR. With NAME it stops only the nodes
# of that name and removes their folder.

set -eu

DOMAIN=example.org
CLIENT_ID="spiffe://$DOMAIN/php/test"

usage() {
	echo "usage: $0 start SERVER_DIR WORK_DIR | nodes WORK_DIR NAME COUNT | stop WORK_DIR [NAME]" >&2
	exit 2
}

make_ca() {
	openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:P-256 -nodes \
		-keyout "$work/ca/$1.key" -out "$work/tls/$1.pem" -subj "/CN=$1" -days 2 \
		-addext "basicConstraints=critical,CA:TRUE,pathlen:$2" \
		-addext "keyUsage=critical,keyCertSign,cRLSign" 2>/dev/null
}

free_port() {
	php -r '$s = stream_socket_server("tcp://127.0.0.1:0"); echo explode(":", stream_socket_get_name($s, false))[1];'
}

# run_node DIR ROLE SET: make the certificate and the configuration of a server in DIR, start it
# and wait until it is ready. SET is the name that stop takes. Sets $port.
run_node() {
	dir=$1
	port=$(free_port)

	mkdir -p "$dir/tls" "$dir/data/extensions"

	# The protobuf tests need rr_protobuf: every server loads it when it is built.
	load=
	if [ -r "$server/build/src/extension/rr_protobuf/rr_protobuf.so" ]; then
		load="extension = $server/build/src/extension/rr_protobuf/rr_protobuf.so"
	fi
	"$certgen" node --host=127.0.0.1 --port="$port" --domain="$DOMAIN" --generate-key --name=node \
		--out-dir="$dir/tls" --days=1 --ca-cert="$work/tls/nodes-ca.pem" \
		--ca-key="$work/ca/nodes-ca.key" >/dev/null 2>&1

	cat > "$dir/rr.conf" <<CONF
[server]
server_role = $2
listen_addr = 127.0.0.1
listen_port = $port
tls_cert = $dir/tls/node.crt
tls_key = $dir/tls/node.key
tls_ca = $work/tls/clients-ca.pem
peer_tls_ca = $work/tls/nodes-ca.pem
pid_file =
client_keepalive_ms = ${RATCHET_TEST_KEEPALIVE_MS:-30000}
[storage]
retention_check_interval = ${RATCHET_TEST_RETENTION_CHECK:-1s}
[security]
file_encryption_enabled = false
kek_path =
admin_principal = $CLIENT_ID
[resources]
network_threads = 1
writer_threads = 1
pin_threads = false
[extensions]
extension_path = extensions
$load
[logging]
level = info
format = text
file = rrd.log
CONF

	"$rrd" --config "$dir/rr.conf" -D "$dir/data" >> "$dir/rrd.out" 2>&1 &
	pid=$!
	echo "$3" > "$work/pids/$pid"

	tries=0
	until grep -q 'rrd) ready\|rrd ready\|forming' "$dir/data/rrd.log" 2>/dev/null; do
		tries=$((tries + 1))
		if [ "$tries" -gt 200 ] || ! kill -0 "$pid" 2>/dev/null; then
			echo "rrd did not start: see $dir/rrd.out and $dir/data/rrd.log" >&2
			exit 1
		fi
		sleep 0.1
	done
}

start() {
	server=$(cd "$1" && pwd)
	mkdir -p "$2"
	work=$(cd "$2" && pwd)
	rrd="$server/build/rrd"
	certgen="$server/build/tools/rr_certgen"
	cli="$server/build/src/cli"

	for f in "$rrd" "$certgen" "$cli/rr_topic" "$cli/rr_acl"; do
		[ -x "$f" ] || { echo "no $f: build the server first" >&2; exit 1; }
	done

	mkdir -p "$work/ca" "$work/tls" "$work/client" "$work/pids"
	chmod 700 "$work/ca"
	echo "$server" > "$work/server-dir"
	make_ca nodes-ca 0
	make_ca clients-ca 1

	"$certgen" --spiffe-id="$CLIENT_ID" --generate-key --name=client --out-dir="$work/client" \
		--days=1 --ca-cert="$work/tls/clients-ca.pem" --ca-key="$work/ca/clients-ca.key" \
		--server-ca="$work/tls/nodes-ca.pem" --force >/dev/null 2>&1

	run_node "$work/standalone" standalone standalone

	conn="--host 127.0.0.1 --port $port --cert $work/client/client.crt --key $work/client/client.key --ca $work/tls/nodes-ca.pem --server-id spiffe://$DOMAIN/node/*"
	# shellcheck disable=SC2086
	"$cli/rr_acl" create-principal $conn --grant 'php-*:all' "$CLIENT_ID" >/dev/null
	# shellcheck disable=SC2086
	"$cli/rr_topic" create-topic $conn php-test >/dev/null 2>&1

	cat <<ENV
export RATCHET_TEST_NODE=127.0.0.1:$port
export RATCHET_TEST_CERT=$work/client/client.crt
export RATCHET_TEST_KEY=$work/client/client.key
export RATCHET_TEST_CA=$work/tls/nodes-ca.pem
export RATCHET_TEST_SERVER_ID='spiffe://$DOMAIN/node/*'
export RATCHET_TEST_CLIENT_ID='$CLIENT_ID'
export RATCHET_TEST_TOPIC=php-test
export RATCHET_TEST_WORK_DIR=$work
export RATCHET_TEST_PID=$pid
ENV
}

nodes() {
	work=$(cd "$1" && pwd)
	[ -f "$work/server-dir" ] || { echo "no server in $work: run start first" >&2; exit 1; }
	server=$(cat "$work/server-dir")
	rrd="$server/build/rrd"
	certgen="$server/build/tools/rr_certgen"

	check_name "$2"
	stop "$work" "$2"

	i=0
	while [ "$i" -lt "$3" ]; do
		run_node "$work/nodes-$2/node$i" clustered "$2"
		echo "127.0.0.1:$port"
		i=$((i + 1))
	done
}

check_name() {
	case "$1" in
		*[!a-z0-9-]* | "") echo "NAME is lower-case letters, digits and -" >&2; exit 2 ;;
	esac
}

# stop WORK_DIR [NAME]: the name of a pid file is the pid, its content the set of the server.
stop() {
	[ -d "$1/pids" ] || return 0

	for f in "$1"/pids/*; do
		[ -f "$f" ] || continue

		if [ $# -eq 2 ] && [ "$(cat "$f")" != "$2" ]; then
			continue
		fi

		kill "$(basename "$f")" 2>/dev/null || true
		rm -f "$f"
	done

	if [ $# -eq 2 ]; then
		check_name "$2"
		rm -rf "${1:?}/nodes-$2"
	fi
}

case "${1:-}" in
	start) [ $# -eq 3 ] || usage; start "$2" "$3" ;;
	nodes) [ $# -eq 4 ] || usage; nodes "$2" "$3" "$4" ;;
	stop) [ $# -eq 2 ] || [ $# -eq 3 ] || usage; shift; stop "$@" ;;
	*) usage ;;
esac
