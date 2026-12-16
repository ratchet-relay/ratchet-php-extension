<?php

/**
 * The classes of the ratchet extension: the PHP client for Ratchet Server, built on librr_client.
 * This file is the API. The argument information of the extension is generated from it.
 *
 * Slice 1: connect, publish one message, the values and exceptions those need.
 * Slice 2: administration of topics, ACL rules and extensions.
 * Slice 3: the cluster: nodes, data groups, settings and founding.
 * Slice 4: the schemas of the rr_protobuf extension, on the server and compiled in PHP.
 * Slice 5: consuming: subscriptions, batches, acks and seeks.
 *
 * The legacy arginfo names 8.2, though 8.3 is the oldest PHP that is supported: with 80300 the
 * generator writes no methods of an interface for PHP 8.3.
 *
 * @generate-class-entries
 * @generate-legacy-arginfo 80200
 */

namespace RatchetRelay {

    /**
     * A connection to a Ratchet cluster, as code that uses one sees it. Type-hint this, not Client, so that a test can pass a fake.
     */
    interface ClientInterface
    {
        /**
         * Publishes one message on its own and waits until the server has committed it. Needs the
         * publish right on the topic. A message whose id the topic already holds is not stored
         * again, so the same message can be sent again after a failure.
         *
         * When the connection turns out to be closed, the client connects again and sends the
         * message once more by itself. The answer is then Duplicate when the first send was
         * stored after all.
         *
         * @throws \ValueError when the topic name is not valid, or the message cannot fit in a
         *         frame of the server
         * @throws Exception\ServerException when the server refuses: DENIED, UNKNOWN_TOPIC,
         *         MESSAGE_TOO_LARGE. NO_LEADER, BUSY and STOPPING are retryable: the message was
         *         not stored, send it again. The client does not wait out an election: retry
         *         NO_LEADER with a wait of your own. The next request after BUSY or STOPPING goes
         *         to another node: the one that answered may stay busy until an admin repairs it,
         *         or is stopping
         * @throws Exception\RejectedException when an extension of the topic refuses the message
         * @throws Exception\ConnectionException when no reply came: the outcome is unknown, send
         *         the message again
         * @throws \Error when the client is closed
         */
        public function send(string $topic, Messaging\OutgoingMessage $message): Messaging\PublishResult;

        /**
         * Opens a named subscription to a topic, on a connection of its own, and subscribes before
         * it returns. Needs the consume right on the topic. The server keeps the place of each
         * subscription name: a subscription opened again resumes after its last ack. Of the
         * consumers of one name, one is active and gets the messages; the others stand by, and
         * one of them takes over when the active one goes.
         *
         * The subscription does not use the connection of the client, and it never goes to the
         * pool of persistent connections: it ends with Subscription::close(), or when the object
         * goes away. Consuming is meant for long-running CLI workers.
         *
         * The open goes to the nodes of the client in turn, and the node asked redirects to the
         * one that serves the subscription. A node that answers Stopping or Busy, or cannot be
         * reached, is passed over. NoLeader and Busy are tried again until the timeout of the
         * client has passed.
         *
         * @param string $topic the topic
         * @param string $name the subscription name, 1 to 127 bytes
         * @param Messaging\SubscribeOptions|null $options batch sizes, and where a name with no
         *        usable place starts. null for the defaults of the server
         * @throws \ValueError for an empty topic or name, or one that is too long
         * @throws Exception\ServerException when the server refuses: Denied without the consume
         *         right, UnknownTopic, CursorBehindRetention when the place of the name was
         *         deleted by retention (subscribe again with StartPosition::Earliest or
         *         StartPosition::Latest to skip the deleted messages), BadRequest, Limit.
         *         NoLeader, Busy and Stopping (retryable) when still refused after the timeout
         * @throws Exception\ConnectionException when no node can be reached
         * @throws Exception\TlsException when TLS fails, or a node does not present the server
         *         identity
         * @throws \Error when the client is closed
         */
        public function subscribe(
            string $topic,
            string $name,
            ?Messaging\SubscribeOptions $options = null,
        ): Messaging\Subscription;

        /**
         * The limits the server sent when this client connected.
         *
         * @throws \Error when the client is closed
         */
        public function serverLimits(): ServerLimits;

        /**
         * Administration: topics, ACL rules and extension calls, on the connection of this client.
         *
         * @throws \Error when the client is closed
         */
        public function admin(): Admin\AdminInterface;

        /**
         * The cluster: its nodes, data groups and settings, on the connection of this client.
         *
         * @throws \Error when the client is closed
         */
        public function cluster(): Cluster\ClusterInterface;

        /**
         * Ends the use of the connection: a persistent one stays open for the next client, any
         * other is closed. Does nothing when the client is already closed. A client that is not
         * closed does the same when the object goes away.
         */
        public function close(): void;
    }

    /**
     * A connection to a Ratchet cluster. The constructor connects to the first node that answers:
     * TLS 1.3 with the client certificate, then the hello. Any node can answer, because a request
     * follows redirects to the node that leads.
     *
     * A request is sent once and answered once: the client never waits and sends it again by
     * itself. When a group has no leader, as during an election, the request throws
     * ServerException with NoLeader; the caller decides how long to wait and whether to retry.
     * ServerException::isRetryable() tells which refusals are safe to send again.
     *
     * A persistent client keeps its connection in the PHP process when the object goes away, and
     * the next client with the same nodes, TLS files, server identity and maxRedirects takes it
     * over, with its own timeout. Before a connection is used again the extension answers the
     * pings that wait on it, and connects again when the server has closed it.
     *
     *     $client = new Client(
     *         nodes: ['node1.example.org:7443'],
     *         tls: new TlsConfig('client.crt', 'client.key', 'ca.crt'),
     *         serverIdentity: 'spiffe://example.org/node/*',
     *     );
     *     $client->send('orders', new OutgoingMessage(MessageId::fromParts('order', '1234', 'created'), $json));
     *
     * @strict-properties
     * @not-serializable
     */

    final class Client implements ClientInterface
    {
        /**
         * @param array<int, string|NodeAddress> $nodes at least one node, as "host:port",
         *        "[ipv6]:port" or a NodeAddress. They are tried in the order given
         * @param TlsConfig $tls the client certificate, its key and the CA of the servers
         * @param string $serverIdentity the SPIFFE ID every node must present, or a prefix that
         *        ends in "*", such as "spiffe://example.org/node/*". Required: a certificate
         *        that only chains to the CA may be the certificate of another client
         * @param int $timeoutMs the time for a connect, a read or a write, in milliseconds
         * @param int $maxRedirects how many redirects one request may follow, 1 or more. A
         *        NO_LEADER answer is not retried: it throws ServerException with NoLeader
         * @param bool $persistent keep the connection in the PHP process for the next client
         * @throws \ValueError for no node, text that is not an address, a serverIdentity that
         *         is empty, is only "*" or has a "*" that is not its last character, a timeout
         *         that is not positive, or a maxRedirects below 1
         * @throws Exception\ConnectionException when no node can be reached
         * @throws Exception\TlsException when the TLS files cannot be read, the handshake fails,
         *         or a node does not present the server identity
         * @throws Exception\ServerException when every node that answered refused the
         *         connection; the code is that of the last one: Stopping (the node stops) or
         *         NotAccepting (it has as many clients as it takes), both retryable
         */
        public function __construct(
            array $nodes,
            TlsConfig $tls,
            string $serverIdentity,
            int $timeoutMs = 10000,
            int $maxRedirects = 5,
            bool $persistent = true,
        ) {}

        public function send(string $topic, Messaging\OutgoingMessage $message): Messaging\PublishResult {}

        public function subscribe(
            string $topic,
            string $name,
            ?Messaging\SubscribeOptions $options = null,
        ): Messaging\Subscription {}

        public function serverLimits(): ServerLimits {}

        public function admin(): Admin\AdminInterface {}

        public function cluster(): Cluster\ClusterInterface {}

        public function close(): void {}
    }

    /**
     * The TLS files of a client, all PEM. The identity of the client is the SPIFFE ID of its
     * certificate. The files are read when a client connects, not here.
     *
     * @strict-properties
     */
    final class TlsConfig
    {
        private readonly string $certFile;

        private readonly string $keyFile;

        private readonly string $caFile;

        /** @throws \ValueError for an empty path */
        public function __construct(string $certFile, string $keyFile, string $caFile) {}

        /** The client certificate. */
        public function certFile(): string {}

        /** The key of the certificate: unencrypted PKCS#8. */
        public function keyFile(): string {}

        /** The CA certificate that signed the certificates of the servers. */
        public function caFile(): string {}
    }

    /**
     * The address of a node: a host and a TCP port. An IPv6 host is kept without brackets, and
     * the text form puts them back: "[::1]:7443".
     *
     * @strict-properties
     */
    final class NodeAddress implements \Stringable
    {
        private readonly string $host;

        private readonly int $port;

        /**
         * @param string $host a host name or an IP address. An IPv6 address may have brackets
         * @throws \ValueError for an empty host, a host longer than 253 bytes, or a port out of
         *         range
         */
        public function __construct(string $host, int $port) {}

        /**
         * Parses "host:port", or "[ipv6]:port" for an IPv6 address.
         *
         * @throws \ValueError for text that is not an address
         */
        public static function parse(string $hostPort): NodeAddress {}

        /** "host:port", or "[ipv6]:port". */
        public function __toString(): string {}

        /** A host name or an IP address, without brackets. */
        public function host(): string {}

        /** 1 to 65535. */
        public function port(): int {}
    }

    /**
     * The limits the server sent when a client connected. Made by Client::serverLimits().
     *
     * @strict-properties
     */
    final class ServerLimits
    {
        private readonly int $maxMessageBytes;

        private readonly int $maxFrameBytes;

        private readonly int $transactionMaxBytes;

        private readonly int $transactionMaxMessages;

        private readonly int $transactionTimeoutMs;

        private readonly int $maxInFlight;

        /**
         * Makes a value by hand, for a test that fakes a server. $maxInFlight defaults to 1, the
         * value of a server that does not pipeline.
         */
        public function __construct(
            int $maxMessageBytes,
            int $maxFrameBytes,
            int $transactionMaxBytes,
            int $transactionMaxMessages,
            int $transactionTimeoutMs,
            int $maxInFlight = 1,
        ) {}

        /** The largest message the server takes, in bytes. A topic may set a lower limit. */
        public function maxMessageBytes(): int {}

        /** The largest frame body the server takes, in bytes. */
        public function maxFrameBytes(): int {}

        /** The most bytes in one transaction. */
        public function transactionMaxBytes(): int {}

        /** The most messages in one transaction. */
        public function transactionMaxMessages(): int {}

        /** How long an open transaction may last, in milliseconds. */
        public function transactionTimeoutMs(): int {}

        /**
         * How many requests a client may send on one connection before it must read a reply, 1 to
         * 256 (the server's `client_max_in_flight`). Information only for now: the extension still
         * sends one request at a time on a connection, because librr_client does not pipeline yet.
         */
        public function maxInFlight(): int {}
    }
}

namespace RatchetRelay\Messaging {

    /**
     * A message to publish: an id, a value and its headers. The value is any bytes: the
     * application serializes it.
     *
     * @strict-properties
     */
    final class OutgoingMessage
    {
        private readonly MessageId $id;

        private readonly string $value;

        private readonly array $headers;

        /**
         * @param array<string, string> $headers at most 8, name => value, sent in their order. A
         *        name is 1 to 32 bytes of letters, digits, '.', '_' and '-', and names that start
         *        with "rr." in any case are the broker's. Names compare without case, so no
         *        two may differ only in case ("Trace-Id" repeats "trace-id"): write them in lower
         *        case. A value is any bytes, at most 512. Header bytes do not count against the
         *        topic's maximum message size.
         * @throws \ValueError when there are more than 8 headers, a name repeats in any case, or
         *         a name or a value breaks these rules
         * @throws \TypeError when a value is not a string
         */
        public function __construct(MessageId $id, string $value, array $headers = []) {}

        /** The id, which the server uses to drop a message it already has. */
        public function id(): MessageId {}

        /** The value, possibly empty. */
        public function value(): string {}

        /**
         * The headers, name => value, in their order. A name of digits alone is an int key, as
         * PHP makes it.
         *
         * @return array<string, string>
         */
        public function headers(): array {}

        /**
         * The value of the header with this name, or null when there is none. Names compare
         * without case (ASCII), as the server compares them.
         */
        public function header(string $name): ?string {}
    }

    /**
     * The 16-byte id of a message, which the server uses as its idempotency key: a message whose
     * id is already stored is not stored again. The caller chooses it, so a message sent again
     * after a failure keeps its id. Never all zeros.
     *
     * random() makes a new id. fromParts() makes a stable id from the parts that identify the message
     * in the application (an order number and an event name, for example), so that a process that
     * starts again sends the same id for the same event.
     *
     * An id cannot be serialized: store toBytes() or toUuid(), and read it with fromBytes() or
     * fromUuid().
     *
     * @strict-properties
     * @not-serializable
     */
    final class MessageId implements \Stringable
    {
        private function __construct() {}

        /** Makes a random id: a UUID version 4. */
        public static function random(): MessageId {}

        /**
         * Makes a stable id from the parts that identify a message. Equal parts give equal ids, in
         * every Ratchet SDK:
         *
         * 1. The input is the bytes of "ratchet.message-id.v1", then for each part its length in
         *    bytes as a 4-byte little-endian unsigned integer and its bytes.
         * 2. The hash is the SHA-256 of the input.
         * 3. The id is the first 16 bytes of the hash, made a UUID version 8 (RFC 9562).
         *
         * The parts are taken as bytes and should be UTF-8, as in the other SDKs. Text is not
         * normalized: the same text in another Unicode normal form gives another id.
         *
         * @param string ...$parts at least one part. An empty part is allowed
         * @throws \ArgumentCountError when there is no part
         */
        public static function fromParts(string ...$parts): MessageId {}

        /**
         * Makes an id from 16 bytes.
         *
         * @throws \ValueError when there are not 16 bytes, or all are zero
         */
        public static function fromBytes(string $bytes): MessageId {}

        /**
         * Makes an id from a UUID in text form: 36 characters, upper or lower case.
         *
         * @throws \ValueError for text that is not a UUID, or the nil UUID (all zeros)
         */
        public static function fromUuid(string $uuid): MessageId {}

        /** The 16 bytes of the id. */
        public function toBytes(): string {}

        /** The id in UUID text form, in lower case. */
        public function toUuid(): string {}

        /** Tells whether the other id has the same 16 bytes. */
        public function equals(MessageId $other): bool {}

        /** The same text as toUuid(). */
        public function __toString(): string {}
    }

    /** What the server did with a published message. */
    enum PublishResult
    {
        /** The message is stored. */
        case Published;

        /** The topic already holds a message with this id: the first one stays. */
        case Duplicate;
    }

    /**
     * A named subscription to a topic, opened with ClientInterface::subscribe(). The server keeps
     * its place by name: a subscription opened again resumes after the last ack. Of the consumers
     * of one name, one is active and gets the messages; the others stand by until it goes.
     *
     *     $sub = $client->subscribe('orders', 'billing', new SubscribeOptions(batchMaxMessages: 500));
     *
     *     while ($running) {
     *         $batch = $sub->take(timeoutMs: 5000);
     *
     *         if ($batch === null) {
     *             continue;
     *         }
     *
     *         foreach ($batch->messages() as $message) {
     *             handle($message->messageId(), $message->value());
     *         }
     *
     *         $batch->ack();
     *     }
     *
     *     $sub->close();
     *
     * When the connection is lost, or the node stops, take() opens the subscription again by
     * itself, always from the last ack: the messages after it come again, marked redelivered.
     * Handle messages idempotently, by their message id or sequence.
     *
     * The server pings a consumer, and the extension answers only while take() waits. A worker
     * that spends more than three keepalive periods of the server (client_keepalive_ms, 30
     * seconds by default) on one batch loses the connection: the next take() opens the
     * subscription again, and the messages of that batch come again.
     *
     * The connection is never persistent: the subscription ends with close(), or when the object
     * and every batch taken from it are gone.
     *
     * @strict-properties
     * @not-serializable
     */
    final class Subscription
    {
        private function __construct() {}

        /**
         * The next batch, or null when none came within the timeout.
         *
         * The wait goes in steps of at most one second. Between them, pcntl signal handlers
         * (with pcntl_async_signals(true)) and the time limit of the script run; after a signal
         * handler has run, take() returns null at once, so a loop can check its flag.
         *
         * When the connection is lost, or the node answers Stopping, take() opens the
         * subscription again, from the last ack, within its timeout. NoLeader and Busy are tried
         * again until the timeout has passed: then take() returns null, and the next call goes on
         * trying. A reopen never applies the start of SubscribeOptions: it never skips a message.
         * A reopen may take up to the timeout of the client beyond timeoutMs, when a node does
         * not answer.
         *
         * The extension answers the pings of the server only while take() waits: take the next
         * batch within three keepalive periods of the server (client_keepalive_ms, 30 seconds by
         * default), or the connection is lost and the messages after the last ack come again.
         *
         * @param int|null $timeoutMs how long to wait, in milliseconds; 0 takes only what has
         *        come already. null waits until a batch comes, or a signal handler has run
         * @throws \ValueError for a negative timeout
         * @throws \RatchetRelay\Exception\SubscriptionEndedException when the subscription was
         *         closed, or the server ended it for good: TopicDeleted, UnknownTopic, Denied
         *         (the consume right was revoked), CursorBehindRetention (the place was deleted
         *         by retention while the subscription was away), BadRequest. Every later call
         *         throws it again
         * @throws \RatchetRelay\Exception\ConnectionException when no node could be reached for
         *         the timeout, or for the timeout of the client when that is shorter. The next
         *         call tries again
         * @throws \RatchetRelay\Exception\TlsException when a reopen fails on TLS
         */
        public function take(?int $timeoutMs = null): ?Batch {}

        /**
         * Moves the subscription: the next batch starts at the position. The server stores the
         * new place at once, as an ack would. Batches taken before are dropped: their messages
         * do not come again unless the position is before them, and their acks do nothing.
         *
         * When the connection is lost, the seek opens the subscription again and seeks once
         * more, within the timeout of the client: a seek sets an absolute place, so it is safe to
         * repeat.
         *
         * The server takes a seek only from the active consumer of the name, and a consumer
         * that was just opened becomes the active one a moment later. So while a subscription
         * has been open less than a second, and has not yet taken a batch or a seek, a seek that
         * is refused with BadRequest is tried again until that second is over: a standby is
         * refused after it.
         *
         * A seek that the server answers with Busy is tried again on the same connection, with a
         * short pause between tries, within the timeout of the client. A node answers Busy while
         * it holds another request that waits for its log entry: another seek, or a change of
         * topics or ACL rules. The Java SDK throws Busy at once instead.
         *
         * @throws \RatchetRelay\Exception\ServerException when the server refuses: BadRequest
         *         while another consumer of the name is the active one, or for a sequence after
         *         the end; CursorBehindRetention for a sequence that is no longer kept; Denied;
         *         NoLeader (retryable), and Busy (retryable) when it lasts for the timeout of the
         *         client: seek again. A refusal keeps the subscription
         * @throws \RatchetRelay\Exception\SubscriptionEndedException as take()
         * @throws \RatchetRelay\Exception\ConnectionException when no node could be reached
         *         within the timeout of the client
         * @throws \RatchetRelay\Exception\TlsException when a reopen fails on TLS
         */
        public function seek(SeekPosition $position): void {}

        /** The topic. */
        public function topic(): string {}

        /** The subscription name. */
        public function name(): string {}

        /**
         * Ends this consumer and closes its connection. The server keeps the place of the name,
         * and a consumer that stands by takes over. Acks sent before the close reach the server.
         * Does nothing when the subscription is already closed.
         */
        public function close(): void {}
    }

    /**
     * Messages that a subscription delivered together, taken with Subscription::take(). The
     * messages are copied into PHP: a batch stays valid after the next take(). Ack it once its
     * messages are handled: the server sends only while fewer than its window of messages (1,000
     * by default) are not acked, and after a reconnect or a takeover it sends again every message
     * after the last ack.
     *
     * A batch keeps its subscription open until both are gone, so that its ack can be sent.
     *
     * Take the next batch within three keepalive periods of the server (client_keepalive_ms, 30
     * seconds by default): the extension answers the pings of the server only while
     * Subscription::take() waits. A worker that spends longer on one batch loses the connection,
     * its ack does nothing, and the messages of the batch come again.
     *
     * @strict-properties
     * @not-serializable
     */
    final class Batch
    {
        private function __construct() {}

        /**
         * The messages, in topic sequence order.
         *
         * @return array<int, IncomingMessage> at least one
         */
        public function messages(): array {}

        /**
         * Acks every message of this batch, and every message before it in the subscription: the
         * ack is cumulative, so ack batches in the order they were taken. It sends one frame and
         * waits for no answer.
         *
         * A quiet no-op for a batch taken before a seek or before the subscription opened again
         * (its messages come again), after close(), and after the subscription ended. When the
         * write fails, the next take() opens the subscription again and the messages come again.
         */
        public function ack(): void {}

        /**
         * Acks the messages of this batch up to and including a sequence, and every message
         * before them: the rest of the batch stays unacked. An ack of an earlier sequence after a
         * later one changes nothing. Otherwise as ack().
         *
         * @param int $sequence the IncomingMessage::sequence() of a message of this batch
         * @throws \ValueError when the sequence is before the first message of this batch or
         *         after its last
         */
        public function ackTo(int $sequence): void {}
    }

    /**
     * One message delivered to a subscription, in a Batch.
     *
     * @strict-properties
     * @not-serializable
     */
    final class IncomingMessage
    {
        private function __construct() {}

        /** The place of the message in the topic, from 1: rising, without gaps inside a batch. */
        public function sequence(): int {}

        /**
         * When the message was committed, to the microsecond, in UTC. The messages of one
         * transaction share it. A new object on each call.
         */
        public function commitTime(): \DateTimeImmutable {}

        /** The id the publisher gave the message. */
        public function messageId(): MessageId {}

        /** The value, possibly empty. */
        public function value(): string {}

        /**
         * The schema version an extension stamped on the message, such as the rr_protobuf
         * version it was valid under. 0 for none.
         */
        public function schemaVersion(): int {}

        /**
         * Whether the message may have been delivered before: after a reconnect, a seek back, or
         * a consumer that took over. A hint, not a guarantee, either way: the server remembers
         * what it sent per node, so a repeat after the subscription moved to another node is not
         * marked. The server sets the flag: a server older than ratchet-server 9fe9e03
         * (2026-12-15) marks no message of a batch, so there this is always false.
         */
        public function isRedelivered(): bool {}

        /**
         * The headers of the message, name => value, in the order the publisher sent them. A name
         * of digits alone is an int key, as PHP makes it. Names that start with "rr." are the
         * broker's; the broker adds none today. Names compare without case: a name that repeats
         * in any case, which only a server older than ratchet-server 21405ea stored, keeps here
         * its first spelling and value.
         *
         * @return array<string, string>
         */
        public function headers(): array {}

        /**
         * The value of the first header with this name, or null when there is none. Names
         * compare without case (ASCII), as the server compares them: header('Trace-Id') finds
         * "trace-id".
         */
        public function header(string $name): ?string {}

        /** Whether this is the first message of its transaction. A message published alone is both. */
        public function isTransactionStart(): bool {}

        /**
         * Whether this is the last message of its transaction, as far as the server could tell
         * when it built the batch.
         */
        public function isTransactionEnd(): bool {}
    }

    /**
     * Where Subscription::seek() moves a subscription: the next message it delivers.
     *
     * @strict-properties
     * @not-serializable
     */
    final class SeekPosition
    {
        private function __construct() {}

        /** The first message that retention has left. */
        public static function earliest(): SeekPosition {}

        /** After the last message: only messages committed from now on. */
        public static function latest(): SeekPosition {}

        /**
         * The message with this topic sequence. The sequence after the last message is allowed:
         * it waits for the next one.
         *
         * @throws \ValueError for a sequence below 1
         */
        public static function sequence(int $sequence): SeekPosition {}

        /**
         * The first message committed at or after a time, or latest() when there is none yet.
         * The time counts to the microsecond.
         *
         * @throws \ValueError for a time before 1970
         */
        public static function time(\DateTimeInterface $time): SeekPosition {}
    }

    /**
     * The options of ClientInterface::subscribe(). A size left null takes the default of the
     * server.
     *
     * @strict-properties
     */
    final class SubscribeOptions
    {
        private readonly ?int $batchMaxMessages;

        private readonly ?int $batchMaxBytes;

        private readonly StartPosition $start;

        /**
         * @param int|null $batchMaxMessages the most messages in one batch, 1 to 4096
         * @param int|null $batchMaxBytes the most bytes in one batch, 1 or more; the server cuts
         *        it to its own maximum
         * @param StartPosition $start where a name with no usable place starts. It applies to
         *        the first open only: a reopen after a lost connection always resumes
         * @throws \ValueError for a size out of range
         */
        public function __construct(
            ?int $batchMaxMessages = null,
            ?int $batchMaxBytes = null,
            StartPosition $start = StartPosition::Resume,
        ) {}

        public function batchMaxMessages(): ?int {}

        public function batchMaxBytes(): ?int {}

        public function start(): StartPosition {}
    }

    /**
     * Where a subscription name with no usable place starts: a name that never acked, or one
     * whose next message retention deleted. A name with a usable place resumes there, whatever
     * the start. It applies only when no other consumer of the name is open: one that stands by
     * keeps the place.
     */
    enum StartPosition
    {
        /**
         * At the first message kept. A place that retention deleted is refused: subscribe()
         * throws ServerException with CursorBehindRetention.
         */
        case Resume;

        /** At the first message kept: the messages retention deleted are skipped. */
        case Earliest;

        /** After the last message: only messages committed from now on. */
        case Latest;
    }
}

namespace RatchetRelay\Admin {

    use RatchetRelay\Client;
    use RatchetRelay\Messaging\MessageId;

    /**
     * The administration calls of a client. Type-hint this, not Admin, so that a test can pass a fake.
     */
    interface AdminInterface
    {
        /** Topics: create, read, update, delete and sample. */
        public function topics(): TopicsInterface;

        /** ACL rules: read and change. */
        public function acls(): AclsInterface;

        /** Calls to the ops that server extensions offer. */
        public function extensions(): ExtensionsInterface;
    }

    /**
     * Administration of the topics, ACL rules and extensions of a cluster. Made by
     * Client::admin(). Every call uses the connection of that client.
     *
     * A call never sends a change twice. Before a call on a connection that was silent for a
     * while, the extension asks the server a question that changes nothing, and connects again
     * when no answer comes: the server closes connections that stay silent too long.
     *
     * @strict-properties
     * @not-serializable
     */

    final class Admin implements AdminInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function topics(): TopicsInterface {}

        public function acls(): AclsInterface {}

        public function extensions(): ExtensionsInterface {}
    }

    /**
     * Topic calls. A topic name has 1 to 255 letters, digits, ".", "_" and "-", and does not
     * start with "." or "__". Changes go to the leader. Reads and samples go to any node and show
     * the view of that node.
     *
     * Every method throws \ValueError for a name that breaks the rule,
     * Exception\ServerException when the server refuses (Denied without the right),
     * Exception\ConnectionException when the connection fails, and \Error when the client is
     * closed.
     *
     * Type-hint this, not Topics, so that a test can pass a fake.
     */
    interface TopicsInterface
    {
        /**
         * Creates a topic, then reads it back (one more request). Needs admin on the name.
         *
         * @param TopicOptions|null $options the settings. null takes the defaults of the server
         * @throws \RatchetRelay\Exception\ServerException with TopicExists when the name is taken
         * @throws \RatchetRelay\Exception\CreatedButNotReadException when the topic was created
         *         but was gone before it could be read back
         */
        public function create(string $name, ?TopicOptions $options = null): TopicInfo;

        /** Reads one topic. null when it does not exist or the caller may not see it. */
        public function get(string $name): ?TopicInfo;

        /**
         * Lists the topics the caller may see: those it may publish to, consume from or
         * administer.
         *
         * @param string|null $pattern an exact name, or a prefix that ends in "*". null lists
         *        every topic
         * @return array<int, TopicInfo> in topic id order
         * @throws \RatchetRelay\Exception\ServerException with Busy (retryable) when topics kept
         *         coming or going during the read
         */
        public function list(?string $pattern = null): array;

        /**
         * Changes settings of a topic. A reduction (a shorter retention, a smaller largest message
         * or segment) is applied without a confirmation step: previewUpdate() shows what it does.
         *
         * @throws \RatchetRelay\Exception\StaleVersionException when the settings changed since
         *         the TopicInfo the change was made from
         * @throws \RatchetRelay\Exception\ServerException with UnknownTopic
         */
        public function update(TopicChange $change): UpdateImpact;

        /**
         * Reports what update() would do, and changes nothing.
         *
         * @throws \RatchetRelay\Exception\ServerException with Busy (retryable): the next request
         *         goes to another node, as after Busy on ClientInterface::send()
         */
        public function previewUpdate(TopicChange $change): UpdateImpact;

        /**
         * Deletes a topic and its messages. A data group that loses its last topic goes with it.
         * A delete cannot be undone.
         *
         * @throws \RatchetRelay\Exception\ServerException with UnknownTopic
         */
        public function delete(string $name): DeleteImpact;

        /**
         * Reports what delete() would remove, and changes nothing.
         *
         * @throws \RatchetRelay\Exception\ServerException with Busy (retryable): the next request
         *         goes to another node, as after Busy on ClientInterface::send()
         */
        public function previewDelete(string $name): DeleteImpact;

        /**
         * Enables or disables extensions on a topic.
         *
         * @throws \RatchetRelay\Exception\StaleVersionException when the extensions changed since
         *         the TopicInfo the change was made from
         * @throws \RatchetRelay\Exception\ServerException with ExtMissing when a node has not
         *         loaded an extension to enable
         */
        public function changeExtensions(ExtensionChange $change): ExtensionImpact;

        /** Reports what changeExtensions() would do, and changes nothing. */
        public function previewExtensions(ExtensionChange $change): ExtensionImpact;

        /**
         * Reads one committed message of a topic, to show what it holds. Needs consume on the
         * topic (admin is not enough) and moves no cursor. Which message is up to the server.
         *
         * @param int|null $budgetBytes the most bytes of key, headers and value to send, 1 or
         *        more. null takes the default of the server. The value is left out when it does
         *        not fit
         * @return SampledMessage|null null when the topic has no message
         * @throws \RatchetRelay\Exception\ServerException with UnknownTopic, Limit when the key
         *         and headers alone pass the budget, or Busy (retryable): the next request goes
         *         to another node, as after Busy on ClientInterface::send()
         */
        public function sample(string $name, ?int $budgetBytes = null): ?SampledMessage;
    }

    /**
     * The TopicsInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */

    final class Topics implements TopicsInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function create(string $name, ?TopicOptions $options = null): TopicInfo {}

        public function get(string $name): ?TopicInfo {}

        public function list(?string $pattern = null): array {}

        public function update(TopicChange $change): UpdateImpact {}

        public function previewUpdate(TopicChange $change): UpdateImpact {}

        public function delete(string $name): DeleteImpact {}

        public function previewDelete(string $name): DeleteImpact {}

        public function changeExtensions(ExtensionChange $change): ExtensionImpact {}

        public function previewExtensions(ExtensionChange $change): ExtensionImpact {}

        public function sample(string $name, ?int $budgetBytes = null): ?SampledMessage {}
    }

    /**
     * The settings of a new topic. Every setting left null takes the default of the server.
     *
     * @strict-properties
     */
    final class TopicOptions
    {
        private readonly ?int $partitions;
        private readonly ?int $maxMessageBytes;
        private readonly ?int $segmentBytes;
        private readonly ?Retention $retention;
        private readonly Encryption $encryption;

        private readonly ?string $group;

        private readonly bool $newGroup;

        private readonly array $extensions;

        /**
         * @param int|null $partitions 1 or more. It cannot be changed later
         * @param int|null $maxMessageBytes the largest message, 1 or more
         * @param int|null $segmentBytes the size of a log segment file, 1 or more
         * @param string|null $group a data group that exists. null is the default group. The
         *        group of a topic cannot be changed later
         * @param bool $newGroup make the group with the topic. It needs a group name
         * @param array<int, string> $extensions the extensions to enable with the topic, at most
         *        8, no name twice
         * @throws \ValueError for a value out of range, newGroup without a group, or a bad
         *         list of extensions
         */
        public function __construct(
            ?int $partitions = null,
            ?int $maxMessageBytes = null,
            ?int $segmentBytes = null,
            ?Retention $retention = null,
            Encryption $encryption = Encryption::ServerDefault,
            ?string $group = null,
            bool $newGroup = false,
            array $extensions = [],
        ) {}

        public function partitions(): ?int {}

        public function maxMessageBytes(): ?int {}

        public function segmentBytes(): ?int {}

        public function retention(): ?Retention {}

        public function encryption(): Encryption {}

        /** The data group the topic joins, or makes when $newGroup is true. */
        public function group(): ?string {}

        /** Whether the create makes the data group. */
        public function isNewGroup(): bool {}

        /** @return array<int, string> */
        public function extensions(): array {}
    }

    /** Encryption at rest of a topic. It cannot be changed later. */
    enum Encryption
    {
        case ServerDefault;
        case On;
        case Off;
    }

    /**
     * How long a topic keeps its messages: a time, for ever, or the default of the server.
     *
     * @strict-properties
     */
    final class Retention
    {
        private readonly ?int $milliseconds;

        private readonly bool $forever;

        private readonly bool $serverDefault;

        private function __construct() {}

        /** @throws \ValueError when it is not 1 or more */
        public static function ofMillis(int $milliseconds): Retention {}

        public static function forever(): Retention {}

        public static function serverDefault(): Retention {}

        /** The time in milliseconds. null for forever() and serverDefault(). */
        public function milliseconds(): ?int {}

        public function isForever(): bool {}

        public function isServerDefault(): bool {}
    }

    /**
     * The settings of a topic and a snapshot of its size.
     *
     * @strict-properties
     */
    final class TopicInfo
    {
        private readonly string $name;
        private readonly int $id;

        private readonly string $group;

        private readonly int $partitions;
        private readonly int $maxMessageBytes;
        private readonly int $segmentBytes;

        private readonly Retention $retention;

        private readonly int $messageCount;

        private readonly bool $encrypted;

        private readonly int $settingsVersion;

        private readonly int $extensionVersion;

        private readonly array $extensions;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            string $name,
            int $id,
            string $group,
            int $partitions,
            int $maxMessageBytes,
            int $segmentBytes,
            Retention $retention,
            int $messageCount,
            bool $encrypted,
            int $settingsVersion,
            int $extensionVersion,
            array $extensions,
        ) {}

        public function name(): string {}

        public function id(): int {}

        /** The data group of the topic: "default" for the default group. */
        public function group(): string {}

        public function partitions(): int {}

        public function maxMessageBytes(): int {}

        public function segmentBytes(): int {}

        /** A time or for ever, never the server default. */
        public function retention(): Retention {}

        /** The messages held now: a snapshot, not exact. */
        public function messageCount(): int {}

        public function isEncrypted(): bool {}

        /** Starts at 1 and goes up with each change of the settings. */
        public function settingsVersion(): int {}

        /** Starts at 1 and goes up with each change of the extensions. */
        public function extensionVersion(): int {}

        /** @return array<int, string> the enabled extensions */
        public function extensions(): array {}
    }

    /**
     * A change of topic settings, made from the TopicInfo that was read: the server refuses it
     * when the settings changed since. Every setting left null stays as it is.
     *
     * @strict-properties
     */
    final class TopicChange
    {
        private readonly string $topic;

        private readonly int $expectedVersion;

        private readonly ?Retention $retention;
        private readonly ?int $maxMessageBytes;
        private readonly ?int $segmentBytes;

        /**
         * @param Retention|null $retention a time or for ever, not the server default
         * @throws \ValueError when no setting is given, or one is out of range
         */
        public function __construct(
            TopicInfo $topic,
            ?Retention $retention = null,
            ?int $maxMessageBytes = null,
            ?int $segmentBytes = null,
        ) {}

        /** The name of the topic. */
        public function topic(): string {}

        /** The settings version the change was made from. */
        public function expectedVersion(): int {}

        public function retention(): ?Retention {}

        public function maxMessageBytes(): ?int {}

        public function segmentBytes(): ?int {}
    }

    /**
     * A change of the enabled extensions of a topic, made from the TopicInfo that was read.
     *
     * @strict-properties
     */
    final class ExtensionChange
    {
        private readonly string $topic;

        private readonly int $expectedVersion;

        private readonly array $enable;

        private readonly array $disable;

        /**
         * @param array<int, string> $enable at most 8 names
         * @param array<int, string> $disable at most 8 names
         * @throws \ValueError for no name at all, a bad name, or a name given twice
         */
        public function __construct(TopicInfo $topic, array $enable = [], array $disable = []) {}

        /** The name of the topic. */
        public function topic(): string {}

        /** The extension version the change was made from. */
        public function expectedVersion(): int {}

        /** @return array<int, string> */
        public function enable(): array {}

        /** @return array<int, string> */
        public function disable(): array {}
    }

    /** A setting of a topic that update() can change. */
    enum TopicSetting
    {
        case Retention;
        case MaxMessageBytes;
        case SegmentBytes;
    }

    /**
     * What a change of topic settings did, or would do.
     *
     * @strict-properties
     */
    final class UpdateImpact
    {
        private readonly int $topicId;

        private readonly int $settingsVersion;

        private readonly array $changed;

        private readonly array $reductions;

        private readonly Retention $oldRetention;
        private readonly Retention $newRetention;
        private readonly int $oldMaxMessageBytes;
        private readonly int $newMaxMessageBytes;
        private readonly int $oldSegmentBytes;
        private readonly int $newSegmentBytes;

        private readonly int $removedFiles;

        private readonly int $removedBytes;
        private readonly int $removedMessages;

        private readonly bool $measured;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $topicId,
            int $settingsVersion,
            array $changed,
            array $reductions,
            Retention $oldRetention,
            Retention $newRetention,
            int $oldMaxMessageBytes,
            int $newMaxMessageBytes,
            int $oldSegmentBytes,
            int $newSegmentBytes,
            int $removedFiles,
            int $removedBytes,
            int $removedMessages,
            bool $measured,
        ) {}

        public function topicId(): int {}

        /** The settings version after the change. For a preview, the current one. */
        public function settingsVersion(): int {}

        /** @return array<int, TopicSetting> the settings whose value changes */
        public function changed(): array {}

        /** @return array<int, TopicSetting> the changed settings that take something away */
        public function reductions(): array {}

        public function oldRetention(): Retention {}

        public function newRetention(): Retention {}

        public function oldMaxMessageBytes(): int {}

        public function newMaxMessageBytes(): int {}

        public function oldSegmentBytes(): int {}

        public function newSegmentBytes(): int {}

        /** The segment files the next retention pass removes. 0 unless the retention is cut. */
        public function removedFiles(): int {}

        public function removedBytes(): int {}

        public function removedMessages(): int {}

        /**
         * Whether the node that answered read the files of the topic. When false, the three
         * removed counts are 0 because they were not measured.
         */
        public function isMeasured(): bool {}
    }

    /**
     * What a delete of a topic removed, or would remove. The counts are a snapshot.
     *
     * @strict-properties
     */
    final class DeleteImpact
    {
        private readonly int $topicId;
        private readonly int $partitions;
        private readonly int $messageCount;

        private readonly int $bytes;

        private readonly int $aclRules;

        private readonly int $activeConsumers;
        private readonly int $cursors;

        private readonly int $stagedTransactions;

        private readonly int $preparedTransactions;

        private readonly ?string $deletedGroup;

        private readonly int $deletedGroupBytes;

        private readonly bool $measured;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $topicId,
            int $partitions,
            int $messageCount,
            int $bytes,
            int $aclRules,
            int $activeConsumers,
            int $cursors,
            int $stagedTransactions,
            int $preparedTransactions,
            ?string $deletedGroup,
            int $deletedGroupBytes,
            bool $measured,
        ) {}

        public function topicId(): int {}

        public function partitions(): int {}

        public function messageCount(): int {}

        /** The size of the files of the topic. */
        public function bytes(): int {}

        /** The ACL rules whose topic pattern is exactly the name: the delete removes them. */
        public function aclRules(): int {}

        public function activeConsumers(): int {}

        public function cursors(): int {}

        /** The open transactions with messages for the topic: the delete rolls them back. */
        public function stagedTransactions(): int {}

        /** The prepared transactions with messages for the topic: the delete aborts them. */
        public function preparedTransactions(): int {}

        /** The data group that goes with the topic, because the topic was its last one. */
        public function deletedGroup(): ?string {}

        public function deletedGroupBytes(): int {}

        /**
         * Whether the node that answered read the counts. When false, messageCount, bytes,
         * activeConsumers, cursors, the two transaction counts and deletedGroupBytes are 0
         * because they were not measured.
         */
        public function isMeasured(): bool {}
    }

    /**
     * What a change of extensions did, or would do.
     *
     * @strict-properties
     */
    final class ExtensionImpact
    {
        private readonly int $topicId;

        private readonly int $extensionVersion;

        private readonly int $added;

        private readonly int $removed;

        private readonly int $enabledCount;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $topicId,
            int $extensionVersion,
            int $added,
            int $removed,
            int $enabledCount,
        ) {}

        public function topicId(): int {}

        /** The extension version after the change. For a preview, the current one. */
        public function extensionVersion(): int {}

        /** The extensions the change enables that were not enabled. */
        public function added(): int {}

        /** The extensions the change disables that were enabled. */
        public function removed(): int {}

        /** The extensions enabled on the topic after the change. */
        public function enabledCount(): int {}
    }

    /**
     * One message of a topic, read with Topics::sample().
     *
     * @strict-properties
     */
    final class SampledMessage
    {
        private readonly int $sequence;

        private readonly \DateTimeImmutable $commitTime;

        private readonly MessageId $messageId;

        private readonly ?string $value;

        private readonly int $valueSize;

        private readonly int $schemaVersion;

        private readonly array $headers;

        /**
         * Makes a value by hand, for a test that fakes a server.
         *
         * @param array<string, string> $headers name => value. Unlike OutgoingMessage, any number
         *        of headers and any names: a stored message may hold the broker's
         * @throws \TypeError when a header value is not a string
         */
        public function __construct(
            int $sequence,
            \DateTimeImmutable $commitTime,
            MessageId $messageId,
            ?string $value,
            int $valueSize,
            int $schemaVersion,
            array $headers = [],
        ) {}

        /** The position of the message in the topic. */
        public function sequence(): int {}

        /** When the message was committed, to the microsecond, in UTC. */
        public function commitTime(): \DateTimeImmutable {}

        public function messageId(): MessageId {}

        /** The value. null when it was left out because it did not fit in the budget. */
        public function value(): ?string {}

        /** The size of the value in bytes, also when $value is null. */
        public function valueSize(): int {}

        /** The schema version an extension stamped on the message, 0 for none. */
        public function schemaVersion(): int {}

        /**
         * The headers of the message, name => value, in the order the publisher sent them, also
         * when the value was left out. A name of digits alone is an int key, as PHP makes it.
         * Names that start with "rr." are the broker's; the broker adds none today. Names compare
         * without case: a name that repeats in any case, which only a server older than
         * ratchet-server 21405ea stored, keeps here its first spelling and value.
         *
         * @return array<string, string>
         */
        public function headers(): array {}

        /**
         * The value of the first header with this name, or null when there is none. Names
         * compare without case (ASCII), as the server compares them: header('Trace-Id') finds
         * "trace-id".
         */
        public function header(string $name): ?string {}
    }

    /**
     * ACL calls. Reads go to any node, changes go to the leader. Any client may list: with admin
     * on "*" it sees every rule, otherwise the rules whose principal pattern matches its own
     * SPIFFE ID and the rules whose topic pattern lies inside a topic pattern it has admin on.
     *
     * Type-hint this, not Acls, so that a test can pass a fake.
     */
    interface AclsInterface
    {
        /**
         * Reads the rules this client may see.
         *
         * @param string|null $principal only the rules whose principal pattern is exactly this
         *        text. null reads every rule. The version is always that of the whole table
         * @throws \RatchetRelay\Exception\ServerException with AclVersion when the table kept
         *         changing during the read
         */
        public function list(?string $principal = null): AclTable;

        /**
         * Applies a change, all rows or none.
         *
         * @return int the new version of the table
         * @throws \ValueError when the change has no row
         * @throws \RatchetRelay\Exception\StaleVersionException when the table changed since the
         *         AclTable the change was made from
         * @throws \RatchetRelay\Exception\ServerException with NotFound when a revoke or a
         *         principal removal finds no rule, Denied without the right
         */
        public function change(AclChange $change): int;
    }

    /**
     * The AclsInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */

    final class Acls implements AclsInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function list(?string $principal = null): AclTable {}

        public function change(AclChange $change): int {}
    }

    /**
     * The ACL rules a client may see, and the version of the table they come from.
     *
     * @strict-properties
     */
    final class AclTable
    {
        private readonly int $version;

        private readonly array $rules;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $version,
            array $rules,
        ) {}

        public function version(): int {}

        /** @return array<int, AclRule> in table order */
        public function rules(): array {}
    }

    /**
     * One ACL rule: what a principal may do on topics. A pattern is a value, or a prefix that
     * ends in "*".
     *
     * @strict-properties
     */
    final class AclRule
    {
        private readonly string $principalPattern;
        private readonly string $topicPattern;

        private readonly array $actions;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            string $principalPattern,
            string $topicPattern,
            array $actions,
        ) {}

        public function principalPattern(): string {}

        public function topicPattern(): string {}

        /** @return array<int, AclAction> */
        public function actions(): array {}
    }

    /** What an ACL rule allows. */
    enum AclAction
    {
        /** Send messages to the topic. */
        case Publish;

        /** Subscribe to the topic and sample it. */
        case Consume;

        /** Create, update and delete the topic, and change its rules. */
        case Admin;

        /** Read health and the node list. Only on "*". */
        case Monitor;
    }

    /**
     * A batch of changes to the ACL rules, made from the AclTable that was read: the server
     * refuses it when the table changed since. The rows apply in order, all or none. At most 64.
     *
     *     $acls->change((new AclChange($acls->list()))
     *         ->grant('spiffe://example.org/billing', 'orders', AclAction::Consume));
     *
     * @strict-properties
     */
    final class AclChange
    {
        private readonly int $expectedVersion;
        private array $rows = [];

        public function __construct(AclTable $table) {}

        /**
         * Adds actions to the rule with these exact patterns, or adds the rule.
         *
         * Returns this change.
         * @throws \ValueError for a pattern that is empty or too long, or a row past the 64th
         * @throws \ArgumentCountError when no action is given
         */
        public function grant(string $principal, string $topic, AclAction ...$actions): AclChange {}

        /**
         * Takes actions away from the rule with these exact patterns. A rule with no action left
         * is deleted.
         *
         * Returns this change.
         * @throws \ValueError as grant()
         */
        public function revoke(string $principal, string $topic, AclAction ...$actions): AclChange {}

        /**
         * Deletes every rule whose principal pattern is exactly this text.
         *
         * Returns this change.
         * @throws \ValueError for a pattern that is empty or too long, or a row past the 64th
         */
        public function removePrincipal(string $principal): AclChange {}
    }

    /**
     * Calls to the ops that server extensions offer. They go to the leader. The server checks
     * the right the op needs on the topic, or on "*" for a global op.
     *
     * Type-hint this, not Extensions, so that a test can pass a fake.
     */
    interface ExtensionsInterface
    {
        /**
         * Calls an op of an extension. A code the op returns is in the reply, never thrown.
         *
         * @param string $extension the extension, such as "rr_protobuf"
         * @param string|null $topic the topic, on which the extension must be enabled. null
         *        calls a global op
         * @param string $body the request, in a form the extension defines, at most 1 MiB
         * @throws \ValueError for a bad name or a body that is too large
         * @throws \RatchetRelay\Exception\ServerException with ExtUnknownOp when there is no
         *         such extension or op, or it is not enabled on the topic
         */
        public function call(
            string $extension,
            string $op,
            ?string $topic = null,
            string $body = '',
        ): ExtensionReply;

        /**
         * The schemas of the rr_protobuf extension, with typed calls.
         *
         * @throws \Error when the extension was built without --enable-ratchet-protobuf: the
         *         classes ProtobufSchemas and CompiledSchema are then not there
         */
        public function protobuf(): \RatchetRelay\Extension\Protobuf\ProtobufSchemasInterface;
    }

    /**
     * The ExtensionsInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */

    final class Extensions implements ExtensionsInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function call(
            string $extension,
            string $op,
            ?string $topic = null,
            string $body = '',
        ): ExtensionReply {}

        public function protobuf(): \RatchetRelay\Extension\Protobuf\ProtobufSchemasInterface {}
    }

    /**
     * The answer of an extension op.
     *
     * @strict-properties
     */
    final class ExtensionReply
    {
        private readonly int $code;

        private readonly string $text;

        private readonly string $body;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $code,
            string $text,
            string $body,
        ) {}

        /** 0 for success, else the code of the op. */
        public function code(): int {}

        /** The reason, set only when the code is not 0. */
        public function text(): string {}

        /** The reply, in a form the extension defines. */
        public function body(): string {}
    }
}

namespace RatchetRelay\Cluster {

    use RatchetRelay\Client;
    use RatchetRelay\NodeAddress;
    use RatchetRelay\TlsConfig;

    /**
     * The cluster a client is connected to: its nodes, its data groups and its settings. Type-hint
     * this, not Cluster, so that a test can pass a fake.
     *
     * Reading needs the monitor or the admin right on "*", a change needs admin on "*".
     */
    interface ClusterInterface
    {
        /** The member nodes: read them, add, promote and remove one. */
        public function nodes(): NodesInterface;

        /** The data groups: read them, and move the leader of one. */
        public function groups(): DataGroupsInterface;

        /** The settings every node of the cluster shares: read and change them. */
        public function settings(): SettingsInterface;

        /**
         * The health of every member, as the node that answers knows it, and the worst state among
         * them. One request: the same node list as NodesInterface::list().
         *
         * @throws \RatchetRelay\Exception\ServerException Denied without monitor or admin on "*"
         * @throws \RatchetRelay\Exception\ConnectionException when no reply came
         */
        public function health(): ClusterHealth;
    }

    /**
     * The ClusterInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */
    final class Cluster implements ClusterInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function nodes(): NodesInterface {}

        public function groups(): DataGroupsInterface {}

        public function settings(): SettingsInterface {}

        public function health(): ClusterHealth {}

    }

    /**
     * The member nodes of a cluster. Type-hint this, not Nodes, so that a test can pass a fake.
     *
     * A node is named by its address as written in its certificate. A change is sent to the leader
     * and is never sent twice. After the leader accepted it, the call waits until the node list
     * shows the result, and throws ChangePendingException when that takes longer than the timeout:
     * the change may still finish. A read of that wait that the node does not take (NoLeader, Busy
     * or Stopping, as during the election a change can start) is made again until the timeout.
     *
     * The wait reads from the leader, which this client stays connected to: a read on this client
     * after the call shows the change. Another node takes the change a moment later, so a read
     * that another node answers, on another client or on this one after it connected again, can
     * still show the old state for a moment. Code that acts on a change reads on the client that
     * made it, or reads again until it sees the change.
     */
    interface NodesInterface
    {
        /**
         * The members, in the order of the node that answered. Any node answers: the request is
         * not sent on to the leader.
         *
         * @return array<int, NodeInfo>
         * @throws \RatchetRelay\Exception\ServerException Denied without monitor or admin on "*"
         * @throws \RatchetRelay\Exception\ConnectionException when no reply came
         */
        public function list(): array;

        /**
         * The health of one node, as that node sees itself: of $node, asked on a connection of
         * its own with the files and the timeout of this client, or of the node this client is
         * connected to when $node is null. The request is never redirected.
         *
         * Degraded does not mean down: a node with the reason GroupNotOpen serves its other
         * groups.
         *
         * @throws \RatchetRelay\Exception\ServerException Denied without monitor or admin on
         *         "*". Busy (retryable) when the node is stuck: treat it as unhealthy
         * @throws \RatchetRelay\Exception\ConnectionException when no reply came: treat the node
         *         as unhealthy
         */
        public function health(?\RatchetRelay\NodeAddress $node = null): NodeHealth;

        /**
         * Adds a node. The node must be running and waiting to be founded (started with no saved
         * member list). First the node gets the member list of the cluster and saves it; then the
         * leader adds it without a vote, and makes it a voter by itself once it has caught up.
         * The cluster must have 2 or more voters.
         *
         * A node that saved the list and was then not added keeps the list: wipe its data folder
         * before it is added again.
         *
         * @param NodeAddress $node the node, as in its certificate
         * @param WaitFor $waitFor Member to return once the node list shows the node, Voter once
         *        it votes
         * @param int $timeoutMs how long to wait after the leader accepted the node
         * @return NodeInfo the new member, as the node list shows it
         * @throws \ValueError for a timeout that is not positive
         * @throws \LogicException when the cluster has fewer than 2 voters (a standalone server
         *         cannot grow): nothing was changed
         * @throws \RatchetRelay\Exception\NodeHoldsMemberListException when the node is not
         *         waiting to be founded: it holds a member list
         * @throws \RatchetRelay\Exception\ServerException when the node or the leader refuses:
         *         MemberExists, MemberIdConflict, Limit, Denied, or Busy (retryable) when another
         *         change is in progress
         * @throws \RatchetRelay\Exception\ChangePendingException when the wait times out
         * @throws \RatchetRelay\Exception\ConnectionException when the node or the cluster did
         *         not answer
         */
        public function add(NodeAddress $node, WaitFor $waitFor = WaitFor::Member, int $timeoutMs = 60000): NodeInfo;

        /**
         * Adds a node that does not vote until promote(), and waits until the node list shows it.
         * Otherwise as add().
         */
        public function addReadOnly(NodeAddress $node, int $timeoutMs = 60000): NodeInfo;

        /**
         * Makes a member a voter and clears its read-only flag, and waits until the node list
         * shows it as a voter. A voter is no error.
         *
         * @throws \ValueError for a timeout that is not positive
         * @throws \RatchetRelay\Exception\ServerException NotCaughtUp (retryable), NotMember,
         *         Denied, Busy (retryable)
         * @throws \RatchetRelay\Exception\ChangePendingException when the wait times out
         */
        public function promote(NodeAddress $node, int $timeoutMs = 60000): NodeInfo;

        /**
         * Removes a member and waits until the node list no longer shows it.
         *
         * @throws \ValueError for a timeout that is not positive
         * @throws \RatchetRelay\Exception\ServerException MemberIsLeader (retryable: the node
         *         leads a group; move each lead with DataGroupsInterface::transferLeader() and
         *         remove again), MinVotersFloor (fewer voters than the setting would be left),
         *         NotMember, Denied, Busy (retryable)
         * @throws \RatchetRelay\Exception\ChangePendingException when the wait times out
         */
        public function remove(NodeAddress $node, int $timeoutMs = 60000): void;
    }

    /**
     * The NodesInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */
    final class Nodes implements NodesInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function list(): array {}

        public function health(?\RatchetRelay\NodeAddress $node = null): NodeHealth {}

        public function add(NodeAddress $node, WaitFor $waitFor = WaitFor::Member, int $timeoutMs = 60000): NodeInfo {}

        public function addReadOnly(NodeAddress $node, int $timeoutMs = 60000): NodeInfo {}

        public function promote(NodeAddress $node, int $timeoutMs = 60000): NodeInfo {}

        public function remove(NodeAddress $node, int $timeoutMs = 60000): void {}
    }

    /** How far NodesInterface::add() waits. */
    enum WaitFor
    {
        /** Until the node list shows the node. */
        case Member;

        /** Until the node list shows the node as a voter. */
        case Voter;
    }

    /**
     * A member node as one node saw it when it answered. It has no leader flag: a leader belongs
     * to a group, see DataGroupInfo::leader().
     *
     * @strict-properties
     */
    final class NodeInfo
    {
        private readonly int $id;

        private readonly NodeAddress $address;

        private readonly bool $voting;

        private readonly bool $readOnly;

        private readonly bool $answeringNode;

        private readonly NodeHealth $health;

        private readonly ?int $healthReportAgeMs;

        private readonly bool $groupNotOpen;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $id,
            NodeAddress $address,
            bool $voting,
            bool $readOnly,
            bool $answeringNode,
            NodeHealth $health,
            ?int $healthReportAgeMs,
            bool $groupNotOpen = false,
        ) {}

        /** The id the leader derived from the address. */
        public function id(): int {}

        public function address(): NodeAddress {}

        /** The node has a vote. */
        public function isVoting(): bool {}

        /** The node stays without a vote until it is promoted. */
        public function isReadOnly(): bool {}

        /** This is the node that answered. */
        public function isAnsweringNode(): bool {}

        /** The health the answering node holds of this node. */
        public function health(): NodeHealth {}

        /** The age of that health report in milliseconds, null when the node never reported. */
        public function healthReportAgeMs(): ?int {}

        /**
         * A member of DataGroupInfo: the node reported that it does not have this group open.
         * It does not serve the group until an admin repairs it, and its health has the reason
         * GroupNotOpen. Always false in NodesInterface::list().
         */
        public function isGroupNotOpen(): bool {}
    }

    /**
     * The health of one node.
     *
     * @strict-properties
     */
    final class NodeHealth
    {
        private readonly HealthState $state;

        private readonly array $reasons;

        private readonly int $unknownReasonBits;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            HealthState $state,
            array $reasons,
            int $unknownReasonBits,
        ) {}

        public function state(): HealthState {}

        /**
         * Why the node is not Ok.
         *
         * @return array<int, HealthReason>
         */
        public function reasons(): array {}

        /** The reason bits this extension has no HealthReason for, 0 when there are none. */
        public function unknownReasonBits(): int {}
    }

    /** The state of a node. */
    enum HealthState
    {
        case Ok;

        /** The node works, with a problem: see the reasons. */
        case Degraded;

        case Unhealthy;

        /** The node that answered holds no recent report of the node. */
        case Unknown;
    }

    /** Why a node is not Ok. */
    enum HealthReason
    {
        /** An extension that a topic has enabled is not loaded on the node. */
        case ExtensionMissing;

        /** The node stopped applying the log, for that extension. */
        case ApplyStopped;

        /**
         * A data group that lists the node as a member is not open on it: the copy is closed,
         * lost or held out. The node is Degraded and serves its other groups. DataGroupInfo
         * shows which group: see NodeInfo::isGroupNotOpen().
         */
        case GroupNotOpen;

        /**
         * The node lost its copy of the cluster group and holds it out. The node is Unhealthy and
         * answers every request but a health request with NoLeader. Repair it: drop the node,
         * wipe its data folder and add it again.
         */
        case ClusterHeldOut;

        /**
         * The log of a data group on the node found its disk full. The node is Degraded. It does
         * not lead that group, and answers a write to it with Busy until space is freed in its
         * txlog_dir. It then resumes by itself, with no restart. Needs ratchet-server 1897c7c or
         * later: an older node never reports it.
         */
        case LogFull;
    }

    /**
     * The health of every member of a cluster, as one node knows it.
     *
     * @strict-properties
     */
    final class ClusterHealth
    {
        private readonly HealthState $worstState;

        private readonly array $nodes;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            HealthState $worstState,
            array $nodes,
        ) {}

        /**
         * The worst state among the members, in the order Ok, Degraded, Unknown, Unhealthy.
         * Unknown when there is no member.
         */
        public function worstState(): HealthState {}

        /**
         * The members, in the order of the node that answered.
         *
         * @return array<int, NodeInfo>
         */
        public function nodes(): array {}
    }

    /**
     * The data groups of a cluster. Type-hint this, not DataGroups, so that a test can pass a
     * fake.
     */
    interface DataGroupsInterface
    {
        /**
         * The groups as the node that answers knows them: the cluster group first, then the
         * default group, then the others in the order they were made. Any node answers.
         *
         * @return array<int, DataGroupInfo>
         * @throws \RatchetRelay\Exception\ServerException Denied without monitor or admin on
         *         "*". Busy (retryable) when the list kept changing while it was read
         * @throws \RatchetRelay\Exception\ConnectionException when no reply came
         */
        public function list(): array;

        /**
         * Moves the leader of a group, the cluster group included, and waits until the transfer
         * is over. The group takes no publish during the transfer, at most one election timeout.
         * A target that leads already is no error.
         *
         * The wait reads from the node that led the group before, which this client stays
         * connected to. Another node can still name the old leader for a moment.
         *
         * @param string $group the name of the group: "cluster", "default" or another
         * @param NodeAddress|null $to the voter that takes over, or null for the one the leader picks
         * @param int $timeoutMs how long to wait for the transfer to end
         * @return NodeInfo the new leader, as the node list of the group shows it
         * @throws \ValueError for an empty group name or a timeout that is not positive
         * @throws \RatchetRelay\Exception\ServerException NotFound (no such group), NotMember,
         *         NotVoter, NotCaughtUp (retryable), NoCandidate, Denied, or Busy (retryable)
         *         when a transfer runs already
         * @throws \RatchetRelay\Exception\LeaderTransferFailedException when the transfer ended
         *         with another leader
         * @throws \RatchetRelay\Exception\ChangePendingException when the wait times out
         */
        public function transferLeader(string $group, ?NodeAddress $to = null, int $timeoutMs = 60000): NodeInfo;
    }

    /**
     * The DataGroupsInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */
    final class DataGroups implements DataGroupsInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function list(): array {}

        public function transferLeader(string $group, ?NodeAddress $to = null, int $timeoutMs = 60000): NodeInfo {}
    }

    /**
     * A data group as one node saw it when it answered. Every cluster has the group "cluster",
     * which holds the membership and no topic, and the group "default".
     *
     * @strict-properties
     */
    final class DataGroupInfo
    {
        private readonly string $name;

        private readonly ?NodeInfo $leader;

        private readonly array $members;

        private readonly array $voters;

        private readonly array $learners;

        private readonly int $topicCount;

        private readonly int $txlogBytes;

        private readonly ?string $zoneFilter;

        private readonly array $tagFilters;

        private readonly bool $clusterGroup;
        private readonly bool $defaultGroup;

        private readonly bool $degraded;

        private readonly bool $hostedByAnsweringNode;

        private readonly bool $leaderTransferRunning;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            string $name,
            ?NodeInfo $leader,
            array $members,
            array $voters,
            array $learners,
            int $topicCount,
            int $txlogBytes,
            ?string $zoneFilter,
            array $tagFilters,
            bool $clusterGroup,
            bool $defaultGroup,
            bool $degraded,
            bool $hostedByAnsweringNode,
            bool $leaderTransferRunning,
        ) {}

        public function name(): string {}

        /** The leader of the group, null when it is not known or the group is not hosted. */
        public function leader(): ?NodeInfo {}

        /**
         * Every member. Empty when the node that answered does not run the group.
         *
         * @return array<int, NodeInfo>
         */
        public function members(): array {}

        /**
         * The members with a vote.
         *
         * @return array<int, NodeInfo>
         */
        public function voters(): array {}

        /**
         * The members without a vote.
         *
         * @return array<int, NodeInfo>
         */
        public function learners(): array {}

        /** The topics in the group. 0 for the cluster group. */
        public function topicCount(): int {}

        /**
         * An upper bound of the bytes of the log of the group on the node that answered. 0 when
         * that node does not run the group.
         */
        public function txlogBytes(): int {}

        /** The zone the group is placed in, null for none. */
        public function zoneFilter(): ?string {}

        /**
         * The tags the group is placed by.
         *
         * @return array<int, string>
         */
        public function tagFilters(): array {}

        public function isClusterGroup(): bool {}

        public function isDefaultGroup(): bool {}

        /**
         * A voter is unhealthy, has no recent report or reported this group as not open on it,
         * or no leader is known. Without isHostedByAnsweringNode(): the answering node is a voter
         * of this group and does not have it open, and the list of members is empty. Ask another
         * node for them.
         */
        public function isDegraded(): bool {}

        /** The node that answered runs this group. When it does not, the members are not known. */
        public function isHostedByAnsweringNode(): bool {}

        /** A leader transfer runs. Only the leader of the group knows. */
        public function isLeaderTransferRunning(): bool {}
    }

    /**
     * The settings every node of a cluster shares. Type-hint this, not Settings, so that a test
     * can pass a fake.
     *
     * A change is sent to the leader and is never sent twice. After the leader accepted it, the
     * call waits until the settings it reads back show the value, and throws
     * ChangePendingException when that takes longer than the timeout.
     *
     * The wait reads from the leader, which this client stays connected to: a read on this client
     * after the call shows the value. Another node takes it a moment later, so a read that
     * another node answers can still show the old value for a moment.
     */
    interface SettingsInterface
    {
        /**
         * The values in use, read from the node that answers.
         *
         * @throws \RatchetRelay\Exception\ServerException Denied without monitor or admin on "*"
         * @throws \RatchetRelay\Exception\ConnectionException when no reply came
         */
        public function get(): ClusterSettings;

        /**
         * The largest frame a node takes, 65536 to 8388608 bytes. Takes effect when each node
         * restarts.
         *
         * @throws \ValueError for a value out of range or a timeout that is not positive
         * @throws \RatchetRelay\Exception\ServerException Denied, Busy (retryable)
         * @throws \RatchetRelay\Exception\ChangePendingException when the wait times out
         */
        public function setMaxFrameBytes(int $bytes, int $timeoutMs = 60000): SettingResult;

        /** The appends a leader keeps in flight to one follower, 1 to 1024. As setMaxFrameBytes(). */
        public function setMaxInflightAppends(int $appends, int $timeoutMs = 60000): SettingResult;

        /**
         * The fewest voters a removal of a node may leave, 2 to 5. The leader refuses a value
         * above the voters there are with MinVotersAbove: add a node first. As
         * setMaxFrameBytes().
         */
        public function setMinVoters(int $voters, int $timeoutMs = 60000): SettingResult;

        /**
         * The most data groups, the default one included, 1 to 256. It stops new groups only.
         * As setMaxFrameBytes().
         */
        public function setMaxGroups(int $groups, int $timeoutMs = 60000): SettingResult;
    }

    /**
     * The SettingsInterface of a client: every call uses the connection of that client.
     *
     * @strict-properties
     * @not-serializable
     */
    final class Settings implements SettingsInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function get(): ClusterSettings {}

        public function setMaxFrameBytes(int $bytes, int $timeoutMs = 60000): SettingResult {}

        public function setMaxInflightAppends(int $appends, int $timeoutMs = 60000): SettingResult {}

        public function setMinVoters(int $voters, int $timeoutMs = 60000): SettingResult {}

        public function setMaxGroups(int $groups, int $timeoutMs = 60000): SettingResult {}
    }

    /**
     * What a change of a setting did.
     *
     * @strict-properties
     */
    final class SettingResult
    {
        private readonly bool $restartRequired;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            bool $restartRequired,
        ) {}

        /** The value takes effect only after each node restarts. */
        public function isRestartRequired(): bool {}
    }

    /**
     * The settings every node of a cluster shares. A cluster takes them when it is founded and
     * always holds a value for each.
     *
     * @strict-properties
     */
    final class ClusterSettings
    {
        private readonly int $maxFrameBytes;

        private readonly int $maxInflightAppends;

        private readonly int $minVoters;

        private readonly int $maxGroups;

        /**
         * Null takes the default of the client library for that setting.
         *
         * @param int|null $maxFrameBytes 65536 to 8388608
         * @param int|null $maxInflightAppends 1 to 1024
         * @param int|null $minVoters 2 to 5
         * @param int|null $maxGroups 1 to 256
         * @throws \ValueError for a value out of its range
         */
        public function __construct(
            ?int $maxFrameBytes = null,
            ?int $maxInflightAppends = null,
            ?int $minVoters = null,
            ?int $maxGroups = null,
        ) {}

        /** The defaults of the client library. */
        public static function defaults(): ClusterSettings {}

        /** The largest frame a node takes, in bytes. */
        public function maxFrameBytes(): int {}

        /** The appends a leader keeps in flight to one follower. */
        public function maxInflightAppends(): int {}

        /** The fewest voters a removal of a node may leave. */
        public function minVoters(): int {}

        /** The most data groups, the default one included. */
        public function maxGroups(): int {}
    }

    /**
     * Founds a cluster from nodes that wait to be founded: servers started with
     * server_role = clustered and no saved member list. It makes its own connection to every
     * node, and never follows a redirect.
     *
     *     $founder = new ClusterFounder(
     *         nodes: ['rr1.example.org:7443', 'rr2.example.org:7443', 'rr3.example.org:7443'],
     *         tls: new TlsConfig($cert, $key, $ca),
     *         serverIdentity: 'spiffe://example.org/node/*',
     *     );
     *     $members = $founder->found();
     *
     * @strict-properties
     * @not-serializable
     */
    final class ClusterFounder
    {
        /** @var array<int, NodeAddress> */
        private readonly array $nodes;
        private readonly TlsConfig $tls;
        private readonly string $serverIdentity;
        private readonly int $voters;
        private readonly ClusterSettings $settings;
        private readonly int $timeoutMs;

        /**
         * @param array<int, string|NodeAddress> $nodes 3 to 16 nodes, each as in its certificate,
         *        no address twice. The first $voters of them vote, the rest do not
         * @param TlsConfig $tls the certificate of an admin, its key and the CA of the servers
         * @param string $serverIdentity as for Client
         * @param int $voters 3 or 5, at most the number of nodes
         * @param ClusterSettings|null $settings the settings the cluster starts with, null for the
         *        defaults. minVoters may not be above $voters
         * @param int $timeoutMs the time for a connect, a read or a write, in milliseconds
         * @throws \ValueError for a list of nodes or a value that breaks these rules
         */
        public function __construct(
            array $nodes,
            TlsConfig $tls,
            string $serverIdentity,
            int $voters = 3,
            ?ClusterSettings $settings = null,
            int $timeoutMs = 10000,
        ) {}

        /**
         * Founds the cluster: connects to every node, asks every node to hold the member list,
         * tells every node to save it, and waits until the leader lists every node with a health
         * report. When a node cannot be reached or refuses to hold the list, every node is told
         * to drop it and nothing is saved.
         *
         * @param int $waitMs how long to wait for the cluster after every node saved the list
         * @return array<int, NodeInfo> the members, as the leader lists them
         * @throws \ValueError for a wait that is not positive
         * @throws \RatchetRelay\Exception\ConnectionException when a node cannot be reached:
         *         nothing was changed
         * @throws \RatchetRelay\Exception\TlsException as for Client
         * @throws \RatchetRelay\Exception\ServerException when a node refuses to hold the list:
         *         NotForming, SelfNotInList, Denied. Nothing was saved
         * @throws \RatchetRelay\Exception\FoundingIncompleteException when some nodes saved the
         *         list and another did not: wipe the data folders of those nodes
         * @throws \RatchetRelay\Exception\ChangePendingException when every node saved the list
         *         but the cluster was not ready in time: it may still become ready
         */
        public function found(int $waitMs = 60000): array {}
    }
}

namespace RatchetRelay\Extension\Protobuf {

    use RatchetRelay\Client;

    /**
     * The protobuf schemas of a topic, kept by the rr_protobuf extension, which must be enabled
     * on the topic. Type-hint this, not ProtobufSchemas, so that a test can pass a fake.
     *
     * A topic has versions of its schema, numbered from 1. A published message must be valid for
     * a version that is active or deprecated. Every call needs the admin right on the topic.
     *
     * Every method throws:
     *
     * @throws \RatchetRelay\Exception\ExtensionCommandException when the extension refuses: see
     *         the CODE_ constants
     * @throws \RatchetRelay\Exception\ServerException when the server refuses: ExtensionMissing
     *         or ExtensionUnknownOp when the extension is not loaded or not enabled on the topic
     * @throws \RatchetRelay\Exception\ConnectionException when no reply came
     * @throws \ValueError for a topic name or a version number that cannot be one
     */
    interface ProtobufSchemasInterface
    {
        /** The request did not decode. */
        public const int CODE_BAD_REQUEST = 1;

        /** No such version. */
        public const int CODE_NO_VERSION = 2;

        /** The schema does not compile or breaks a rule, or the state of the version forbids it. */
        public const int CODE_REFUSED = 3;

        /** Another change came first: retry. */
        public const int CODE_CONFLICT = 4;

        /** Over a limit of the extension, such as the number of versions. */
        public const int CODE_LIMIT = 5;

        /** A failure inside the extension. */
        public const int CODE_INTERNAL = 6;

        /** The node does not lead: retry. */
        public const int CODE_NOT_LEADER = 7;

        /**
         * Registers a new version of the schema, and returns its number.
         *
         * @param string $rootMessage the full name of the message a published value must be,
         *        such as "shop.v1.Order"
         * @param array<string, string> $files file name to proto3 text. The first file is the one
         *        that declares the root message; the others are what it imports
         * @throws \ValueError for no file, a file name that is not a string, or a bundle over
         *         the limits of the extension (32 files, 256 KiB)
         */
        public function register(string $topic, string $rootMessage, array $files): int;

        /**
         * As register(), with the files read from disk and named by their base name.
         *
         * @param array<int, string> $paths the first is the file that declares the root message
         * @throws \ValueError for a file that cannot be read, or two with the same base name
         */
        public function registerFiles(string $topic, string $rootMessage, array $paths): int;

        /**
         * Every version of the topic, oldest first. A purged version is listed as retired.
         *
         * @return array<int, SchemaVersion>
         */
        public function list(string $topic): array;

        /**
         * One version with its files: version $version, or the newest that is not retired when
         * $version is null. Null when there is no such version, or when it was purged.
         */
        public function get(string $topic, ?int $version = null): ?ProtobufSchema;

        /** Marks a version as deprecated: it still accepts messages. Does nothing when it is. */
        public function deprecate(string $topic, int $version): void;

        /** Retires a version: it accepts no message any more and cannot come back. */
        public function retire(string $topic, int $version): void;

        /** Deletes the text of a retired version. Its number stays taken. */
        public function purge(string $topic, int $version): void;

        /**
         * Reads every version of the topic that is active or deprecated and compiles them into
         * one CompiledSchema, as the extension does: its validate() says what the server
         * accepts on the topic, until a version is registered or retired there. Null when the
         * topic has no such version. One list request, then one show request per version.
         *
         * @throws \RatchetRelay\Exception\SchemaCompileException when the versions do not
         *         compile here, which a server of another version may cause
         */
        public function compileAccepted(string $topic): ?CompiledSchema;
    }

#ifdef HAVE_RATCHET_PROTOBUF
    /**
     * The ProtobufSchemasInterface of a client: every call uses the connection of that client.
     * Only in an extension that was built with --enable-ratchet-protobuf.
     *
     * @strict-properties
     * @not-serializable
     */
    final class ProtobufSchemas implements ProtobufSchemasInterface
    {
        private readonly Client $client;

        private function __construct() {}

        public function register(string $topic, string $rootMessage, array $files): int {}

        public function registerFiles(string $topic, string $rootMessage, array $paths): int {}

        public function list(string $topic): array {}

        public function get(string $topic, ?int $version = null): ?ProtobufSchema {}

        public function deprecate(string $topic, int $version): void {}

        public function retire(string $topic, int $version): void {}

        public function purge(string $topic, int $version): void {}

        public function compileAccepted(string $topic): ?CompiledSchema {}
    }
#endif

    /** The state of a version of a schema. */
    enum SchemaState
    {
        /** Accepts messages. */
        case Active;

        /** Accepts messages, and is on its way out. */
        case Deprecated;

        /** Accepts no message. */
        case Retired;
    }

    /**
     * A version of the schema of a topic, as ProtobufSchemasInterface::list() gives it.
     *
     * @strict-properties
     */
    final class SchemaVersion
    {
        private readonly int $version;
        private readonly SchemaState $state;

        public function __construct(int $version, SchemaState $state) {}

        public function version(): int {}

        public function state(): SchemaState {}
    }

    /**
     * A version of the schema of a topic with its text.
     *
     * @strict-properties
     */
    final class ProtobufSchema
    {
        private readonly int $version;
        private readonly SchemaState $state;

        private readonly string $rootMessage;

        private readonly array $files;

        /** @param array<string, string> $files */
        public function __construct(int $version, SchemaState $state, string $rootMessage, array $files) {}

        public function version(): int {}

        public function state(): SchemaState {}

        /** The full name of the root message. */
        public function rootMessage(): string {}

        /** @return array<string, string> file name to proto3 text, the root file first */
        public function files(): array {}
    }

#ifdef HAVE_RATCHET_PROTOBUF
    /**
     * A schema that was compiled in this process, with the compiler of the rr_protobuf extension:
     * no server is asked. Only in an extension that was built with --enable-ratchet-protobuf. It checks a schema before it is registered, and a message before it is
     * published.
     *
     * compile() makes one version. The server accepts a message that is valid for any version of
     * the topic that is active or deprecated: compileVersions() and
     * ProtobufSchemasInterface::compileAccepted() make that union.
     *
     * @strict-properties
     * @not-serializable
     */
    final class CompiledSchema
    {
        private readonly string $rootMessage;

        private readonly array $versions;

        private function __construct() {}

        /**
         * Compiles a schema, as the extension does when it is registered.
         *
         * @param array<string, string> $files as ProtobufSchemasInterface::register()
         * @throws \RatchetRelay\Exception\SchemaCompileException when the schema does not compile
         * @throws \ValueError as ProtobufSchemasInterface::register()
         */
        public static function compile(string $rootMessage, array $files): CompiledSchema {}

        /**
         * As compile(), with the files read from disk and named by their base name.
         *
         * @param array<int, string> $paths
         */
        public static function compileFiles(string $rootMessage, array $paths): CompiledSchema {}

        /**
         * Compiles the versions of a topic into one schema, as the extension does: the versions
         * that are active or deprecated, each checked against the ones before it. A message is
         * valid when it is valid for one of them. Retired versions are left out.
         *
         * To check a new version before it is registered, pass the versions of the topic and
         * the new one with the next number and the state Active.
         *
         * @param array<int, ProtobufSchema> $schemas in any order, no version number twice
         * @throws \RatchetRelay\Exception\SchemaCompileException when a version does not
         *         compile, or is not compatible with the versions before it
         * @throws \ValueError for no version that is active or deprecated, or more than 16
         */
        public static function compileVersions(array $schemas): CompiledSchema {}

        /**
         * Checks the bytes of a message against the root message, as the extension does when the
         * message is published. Null when the message is valid, else the first violation.
         */
        public function validate(string $message): ?MessageViolation {}

        /** The full name of the root message: of the newest version, when there are several. */
        public function rootMessage(): string {}

        /**
         * @return array<int, int> the numbers of the versions a message may be valid for, oldest
         *      first. Empty after compile() and compileFiles(), which have no number
         */
        public function versions(): array {}
    }
#endif

    /** Why a message is not valid for a schema. */
    enum ViolationCode
    {
        /** A truncated or bad varint, tag, length or wire type. */
        case Malformed;

        /** A field number the message type does not have. */
        case UnknownField;

        /** A field with another wire type than its type has, or a group. */
        case WireType;

        /** A number that the enum does not have. */
        case UnknownEnum;

        /** A string that is not UTF-8. */
        case Utf8;

        /** A number out of the range of its type. */
        case Range;

        /** A field that is not repeated, more than once. */
        case RepeatedSingular;

        /** Two fields of one oneof. */
        case Oneof;

        /** More levels of messages than the extension reads. */
        case Depth;

        /** The violations left no version that accepts the message. */
        case NoVersion;
    }

    /**
     * The first violation of a message that is not valid. It holds numbers only, never a value
     * of the message.
     *
     * @strict-properties
     */
    final class MessageViolation
    {
        private readonly ViolationCode $code;

        private readonly int $field;

        private readonly array $path;

        private readonly int $offset;

        private readonly string $text;

        /** @param array<int, int> $path */
        public function __construct(ViolationCode $code, int $field, array $path, int $offset, string $text) {}

        public function code(): ViolationCode {}

        /** The number of the field the violation is about, 0 when it is about none. */
        public function field(): int {}

        /** @return array<int, int> the field numbers that open the levels under the root */
        public function path(): array {}

        /** The position in the message where the check failed. */
        public function offset(): int {}

        /** As the server words it, such as "unknown field 14 at path 3.1, offset 120". */
        public function text(): string {}
    }
}

namespace RatchetRelay\Exception {

    /** The base of every exception the extension throws for a failure outside the program. */
    abstract class RatchetException extends \RuntimeException
    {
        /** Tells whether the same call may succeed when it is made again. */
        abstract public function isRetryable(): bool;
    }

    /**
     * A connect, read or write failed or timed out, the server sent bytes that break the protocol,
     * or a request followed more redirects than it may. Always retryable: the next request
     * connects again.
     */
    final class ConnectionException extends RatchetException
    {
        public function isRetryable(): bool {}
    }

    /**
     * A TLS failure: the certificate or key files, the handshake, or a server identity that does
     * not match. Never retryable: a retry does not help until the configuration changes.
     */
    final class TlsException extends RatchetException
    {
        public function isRetryable(): bool {}
    }

    /** The server refused a request. */
    final class ServerException extends RatchetException
    {
        private readonly ErrorCode $errorCode;

        private readonly int $rawCode;

        public function __construct(string $message, ErrorCode $errorCode, int $rawCode) {}

        /**
         * true for the codes the server marks as worth a retry: NoLeader, Busy, NotAccepting,
         * NotCaughtUp, MemberIsLeader, Forming, Founded and Stopping. NoLeader, Busy and Stopping
         * mean the node did not take the request: sending it again is always safe.
         */
        public function isRetryable(): bool {}

        /** The code the server sent, ErrorCode::Unknown for one this extension does not know. */
        public function errorCode(): ErrorCode {}

        /** The number the server sent, also for ErrorCode::Unknown. */
        public function rawCode(): int {}
    }

    /**
     * An extension of the topic refused a published message, for example rr_protobuf for a value
     * that is not valid under the schema of the topic. Never retryable: the same message is
     * refused again.
     */
    final class RejectedException extends RatchetException
    {
        private readonly string $extension;

        private readonly int $extensionCode;

        private readonly string $text;

        public function __construct(
            string $message,
            string $extension,
            int $extensionCode,
            string $text,
        ) {}

        public function isRetryable(): bool {}

        /** The extension that refused the message, such as "rr_protobuf". */
        public function extension(): string {}

        /** The code of the extension, 1 or more. What it means depends on the extension. */
        public function extensionCode(): int {}

        /** The reason the extension gave, possibly empty. It never holds values of the message. */
        public function text(): string {}
    }

    /**
     * A subscription ended for good: it was closed, or the server ended it. Opening the name
     * again may work where the cause allows, but taking from this subscription never will. Never
     * retryable.
     */
    final class SubscriptionEndedException extends RatchetException
    {
        private readonly ?ErrorCode $errorCode;

        public function __construct(string $message, ?ErrorCode $errorCode) {}

        public function isRetryable(): bool {}

        /**
         * Why the server ended it: TopicDeleted, UnknownTopic, Denied (the consume right was
         * revoked), CursorBehindRetention or BadRequest. null when the program closed it.
         */
        public function errorCode(): ?ErrorCode {}
    }

    /**
     * A topic or ACL change was made from an old snapshot: the settings or the table changed
     * since. Never retryable as it is: read again and make the change again.
     */
    final class StaleVersionException extends RatchetException
    {
        public function isRetryable(): bool {}
    }

    /**
     * Topics::create() made the topic, but it was gone before it could be read back. Never
     * retryable: the create already happened.
     */
    final class CreatedButNotReadException extends RatchetException
    {
        private readonly string $topicName;
        private readonly int $topicId;

        public function __construct(string $message, string $topicName, int $topicId) {}

        public function isRetryable(): bool {}

        public function topicName(): string {}

        public function topicId(): int {}
    }

    /**
     * A change was accepted, but its result did not show before the timeout: a membership change,
     * a setting, a leader transfer or a founding. The change may still finish. Never retryable:
     * read the state before anything is sent again.
     */
    final class ChangePendingException extends RatchetException
    {
        public function isRetryable(): bool {}
    }

    /**
     * A founding failed after some nodes saved the member list. Those nodes are members of a
     * cluster that does not exist: stop them and wipe their data folders. Never retryable.
     */
    final class FoundingIncompleteException extends RatchetException
    {
        private readonly array $committedNodes;

        public function __construct(string $message, array $committedNodes) {}

        public function isRetryable(): bool {}

        /**
         * The nodes that saved the member list.
         *
         * @return array<int, \RatchetRelay\NodeAddress>
         */
        public function committedNodes(): array {}
    }

    /**
     * A leader transfer started but ended with another leader: another voter won, or the server
     * gave the transfer up. Always retryable.
     */
    final class LeaderTransferFailedException extends RatchetException
    {
        private readonly string $group;

        private readonly ?\RatchetRelay\Cluster\NodeInfo $leader;

        public function __construct(string $message, string $group, ?\RatchetRelay\Cluster\NodeInfo $leader) {}

        public function isRetryable(): bool {}

        public function group(): string {}

        /** The node that leads now, null when no leader is known. It may change again. */
        public function leader(): ?\RatchetRelay\Cluster\NodeInfo {}
    }

    /**
     * NodesInterface::add() found a node that does not wait to be founded: it holds a member
     * list, from a failed add, a removal or another cluster. Wipe its data folder and start it
     * again. Nothing was changed. Never retryable.
     */
    final class NodeHoldsMemberListException extends RatchetException
    {
        private readonly \RatchetRelay\NodeAddress $node;

        public function __construct(string $message, \RatchetRelay\NodeAddress $node) {}

        public function isRetryable(): bool {}

        public function node(): \RatchetRelay\NodeAddress {}
    }

    /**
     * A typed call of an extension, such as a ProtobufSchemasInterface method, got a code that is
     * not 0 from the extension. Retryable for the codes that say so: for rr_protobuf, a conflict
     * and a node that does not lead.
     */
    final class ExtensionCommandException extends RatchetException
    {
        private readonly string $extension;

        private readonly string $op;

        private readonly int $commandCode;

        private readonly string $text;

        public function __construct(string $message, string $extension, string $op, int $commandCode, string $text) {}

        public function isRetryable(): bool {}

        /** The extension, such as "rr_protobuf". */
        public function extension(): string {}

        /** The op, such as "register". */
        public function op(): string {}

        /** The code of the extension: for rr_protobuf, a ProtobufSchemasInterface::CODE_ value. */
        public function commandCode(): int {}

        /** The reason the extension gave, which may be empty. */
        public function text(): string {}
    }

    /**
     * A schema does not compile. Never retryable. The position is in sourceFile, sourceLine and
     * sourceColumn: file and line are, as in every exception, where it was thrown.
     */
    final class SchemaCompileException extends RatchetException
    {
        private readonly ?string $sourceFile;

        private readonly int $sourceLine;

        private readonly int $sourceColumn;

        private readonly string $subject;

        private readonly string $reason;

        public function __construct(string $message, ?string $sourceFile, int $sourceLine, int $sourceColumn, string $subject, string $reason) {}

        public function isRetryable(): bool {}

        /** The name of the file the error is in, null when it is in none. */
        public function sourceFile(): ?string {}

        /** The line in the file, from 1, or 0 when the error has no position. */
        public function sourceLine(): int {}

        /** The column in the line, from 1, or 0 when the error has no position. */
        public function sourceColumn(): int {}

        /** The name or the text the error is about, which may be empty. */
        public function subject(): string {}

        /** What is wrong, in fixed words. */
        public function reason(): string {}
    }

    /**
     * The code of an error the server sent. A code this extension does not know is Unknown:
     * ServerException::rawCode() keeps its number.
     */
    enum ErrorCode
    {
        /** A code this extension does not know. */
        case Unknown;

        /** A malformed or unsupported request. */
        case BadRequest;

        /** The principal may not do this. */
        case Denied;

        /** The topic name or id is taken. */
        case TopicExists;

        /** No leader is known: the request was not taken. Retryable after a wait. */
        case NoLeader;

        /** The node is at its connection limit. */
        case TooManyConnections;

        /** The node did not take the request: it was never logged. Retryable. */
        case Busy;

        /** The node failed: the outcome may be unknown. */
        case Internal;

        /** The ACL table changed: read it and try again. */
        case AclVersion;

        /** The rule does not exist. */
        case NotFound;

        /** A fixed capacity is full. */
        case Limit;

        /** The topic does not exist. */
        case UnknownTopic;

        /** The message is above the topic limit. */
        case MessageTooLarge;

        /** The transaction passes a size or count limit. */
        case TxnTooLarge;

        /** The transaction is gone: timeout or leader change. */
        case TxnAborted;

        /** No open transaction, or a transaction id the node does not know. */
        case TxnUnknown;

        /** A rollback of a transaction that is already committed. */
        case TxnCommitted;

        /** The subscription is not open on this connection. */
        case UnknownSubscription;

        /** The next message was deleted by retention. */
        case CursorBehindRetention;

        /** The topic of the subscription was dropped. */
        case TopicDeleted;

        /** The topic settings changed: read them and try again. */
        case TopicVersion;

        /** The change reduces something and was not confirmed. */
        case ConfirmRequired;

        /** A prepare holds a message id that is already taken. */
        case Conflict;

        /** An extension is not loaded on a node. */
        case ExtMissing;

        /** No such extension or op, or it is not enabled on the topic. */
        case ExtUnknownOp;

        /** An extension of the topic failed on this node: publishes are refused. */
        case ExtFailed;

        /** This node takes no clients without admin or monitor. Retryable on another node. */
        case NotAccepting;

        /** The node is already a member. */
        case MemberExists;

        /** The node is not a member. */
        case NotMember;

        /** The node has not caught up with the log. Retryable. */
        case NotCaughtUp;

        /** The leader cannot be removed. Retryable after another node leads. */
        case MemberIsLeader;

        /** Another member has the id of this address. */
        case MemberIdConflict;

        /** The node waits to be founded. Retryable. */
        case Forming;

        /** A founding request to a node that is already a member. */
        case NotForming;

        /** The address of the node is not in the member list. */
        case SelfNotInList;

        /** A founding commit without a held list, or with another list. */
        case FoundMismatch;

        /** The removal would leave fewer voters than the minimum. */
        case MinVotersFloor;

        /** The minimum voters is above the voters: add a node first. */
        case MinVotersAbove;

        /** The topics of a transaction are in two data groups. */
        case TxnGroups;

        /** The data group name is taken. */
        case GroupExists;

        /** The node is a member of the group without a vote: it cannot lead. */
        case NotVoter;

        /** No other voter of the group is healthy and caught up: no node can take the lead. */
        case NoCandidate;

        /** The node saved its member list and restarts as a member. Retryable. */
        case Founded;

        /**
         * The node is stopping and did not take the request. Retryable on another node: the next
         * request of the client goes to another node.
         */
        case Stopping;
    }
}
