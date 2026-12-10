#!/bin/sh
# Start or stop a standalone Ratchet server for the tests that need one.
#
#   scripts/local-rrd.sh start SERVER_DIR WORK_DIR   # prints the RATCHET_TEST_* settings
#   scripts/local-rrd.sh stop WORK_DIR
#
# SERVER_DIR is a ratchet-server source folder that was built with CMake (build/rrd,
# build/tools/rr_certgen, build/src/cli). WORK_DIR is a new folder for the certificates, the
# configuration and the data. start makes the topic "php-test" and gives the test client every
# right on "php-*". Run the output through eval, then "make test".

set -eu

DOMAIN=example.org
CLIENT_ID="spiffe://$DOMAIN/php/test"

usage() {
	echo "usage: $0 start SERVER_DIR WORK_DIR | stop WORK_DIR" >&2
	exit 2
}

make_ca() {
	openssl req -x509 -newkey ec -pkeyopt ec_paramgen_curve:P-256 -nodes \
		-keyout "$work/ca/$1.key" -out "$work/tls/$1.pem" -subj "/CN=$1" -days 2 \
		-addext "basicConstraints=critical,CA:TRUE,pathlen:$2" \
		-addext "keyUsage=critical,keyCertSign,cRLSign" 2>/dev/null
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

	port=$(php -r '$s = stream_socket_server("tcp://127.0.0.1:0"); echo explode(":", stream_socket_get_name($s, false))[1];')

	mkdir -p "$work/ca" "$work/tls" "$work/client" "$work/data/extensions"
	chmod 700 "$work/ca"
	make_ca nodes-ca 0
	make_ca clients-ca 1

	"$certgen" node --host=127.0.0.1 --port="$port" --domain="$DOMAIN" --generate-key --name=node \
		--out-dir="$work/tls" --days=1 --ca-cert="$work/tls/nodes-ca.pem" \
		--ca-key="$work/ca/nodes-ca.key" >/dev/null
	"$certgen" --spiffe-id="$CLIENT_ID" --generate-key --name=client --out-dir="$work/client" \
		--days=1 --ca-cert="$work/tls/clients-ca.pem" --ca-key="$work/ca/clients-ca.key" \
		--server-ca="$work/tls/nodes-ca.pem" --force >/dev/null

	cat > "$work/rr.conf" <<CONF
[server]
server_role = standalone
listen_addr = 127.0.0.1
listen_port = $port
tls_cert = $work/tls/node.crt
tls_key = $work/tls/node.key
tls_ca = $work/tls/clients-ca.pem
peer_tls_ca = $work/tls/nodes-ca.pem
pid_file =
client_keepalive_ms = ${RATCHET_TEST_KEEPALIVE_MS:-30000}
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
[logging]
level = info
format = text
file = rrd.log
CONF

	"$rrd" --config "$work/rr.conf" -D "$work/data" >> "$work/rrd.out" 2>&1 &
	echo $! > "$work/rrd.pid"

	tries=0
	until grep -q 'rrd) ready\|rrd ready' "$work/data/rrd.log" 2>/dev/null; do
		tries=$((tries + 1))
		if [ "$tries" -gt 200 ] || ! kill -0 "$(cat "$work/rrd.pid")" 2>/dev/null; then
			echo "rrd did not start: see $work/rrd.out and $work/data/rrd.log" >&2
			exit 1
		fi
		sleep 0.1
	done

	conn="--host 127.0.0.1 --port $port --cert $work/client/client.crt --key $work/client/client.key --ca $work/tls/nodes-ca.pem --server-id spiffe://$DOMAIN/node/*"
	# shellcheck disable=SC2086
	"$cli/rr_acl" create-principal $conn --grant 'php-*:all' "$CLIENT_ID" >/dev/null
	# shellcheck disable=SC2086
	"$cli/rr_topic" create-topic $conn php-test >/dev/null

	cat <<ENV
export RATCHET_TEST_NODE=127.0.0.1:$port
export RATCHET_TEST_CERT=$work/client/client.crt
export RATCHET_TEST_KEY=$work/client/client.key
export RATCHET_TEST_CA=$work/tls/nodes-ca.pem
export RATCHET_TEST_SERVER_ID='spiffe://$DOMAIN/node/*'
export RATCHET_TEST_TOPIC=php-test
export RATCHET_TEST_PID=$(cat "$work/rrd.pid")
ENV
}

stop() {
	if [ -f "$1/rrd.pid" ]; then
		kill "$(cat "$1/rrd.pid")" 2>/dev/null || true
		rm -f "$1/rrd.pid"
	fi
}

case "${1:-}" in
	start) [ $# -eq 3 ] || usage; start "$2" "$3" ;;
	stop) [ $# -eq 2 ] || usage; stop "$2" ;;
	*) usage ;;
esac
