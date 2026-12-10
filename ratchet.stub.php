<?php

/**
 * The classes of the ratchet extension: the PHP client for Ratchet Server, built on librr_client.
 * This file is the API. The argument information of the extension is generated from it.
 *
 * Slice 1: connect, publish one message, the values and exceptions those need.
 * Slice 2: administration of topics, ACL rules and extensions.
 *
 * @generate-class-entries
 * @generate-legacy-arginfo 80300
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
         *         MESSAGE_TOO_LARGE. BUSY is retryable: the message was not stored, send it again
         * @throws Exception\RejectedException when an extension of the topic refuses the message
         * @throws Exception\ConnectionException when no reply came: the outcome is unknown, send
         *         the message again
         * @throws \Error when the client is closed
         */
        public function send(string $topic, Messaging\Message $message): Messaging\PublishResult;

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
     * A persistent client keeps its connection in the PHP process when the object goes away, and
     * the next client with the same nodes, TLS files and server identity takes it over. Before a
     * connection is used again the extension answers the pings that wait on it, and connects again
     * when the server has closed it.
     *
     *     $client = new Client(
     *         nodes: ['node1.example.org:7443'],
     *         tls: new TlsConfig('client.crt', 'client.key', 'ca.crt'),
     *         serverIdentity: 'spiffe://example.org/node/*',
     *     );
     *     $client->send('orders', new Message(MessageId::from('order', '1234', 'created'), $json));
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
         * @param int $maxRedirects how many redirects and leader retries one request may
         *        follow, 1 or more
         * @param bool $persistent keep the connection in the PHP process for the next client
         * @throws \ValueError for no node, text that is not an address, a serverIdentity that
         *         is empty, is only "*" or has a "*" that is not its last character, a timeout
         *         that is not positive, or a maxRedirects below 1
         * @throws Exception\ConnectionException when no node can be reached
         * @throws Exception\TlsException when the TLS files cannot be read, the handshake fails,
         *         or a node does not present the server identity
         * @throws Exception\ServerException when the server refuses the client
         */
        public function __construct(
            array $nodes,
            TlsConfig $tls,
            string $serverIdentity,
            int $timeoutMs = 10000,
            int $maxRedirects = 5,
            bool $persistent = true,
        ) {}

        public function send(string $topic, Messaging\Message $message): Messaging\PublishResult {}

        public function serverLimits(): ServerLimits {}

        public function admin(): Admin\AdminInterface {}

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
        /** The client certificate. */
        public readonly string $certFile;

        /** The key of the certificate: unencrypted PKCS#8. */
        public readonly string $keyFile;

        /** The CA certificate that signed the certificates of the servers. */
        public readonly string $caFile;

        /** @throws \ValueError for an empty path */
        public function __construct(string $certFile, string $keyFile, string $caFile) {}
    }

    /**
     * The address of a node: a host and a TCP port. An IPv6 host is kept without brackets, and
     * the text form puts them back: "[::1]:7443".
     *
     * @strict-properties
     */
    final class NodeAddress implements \Stringable
    {
        /** A host name or an IP address, without brackets. */
        public readonly string $host;

        /** 1 to 65535. */
        public readonly int $port;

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
    }

    /**
     * The limits the server sent when a client connected. Made by Client::serverLimits().
     *
     * @strict-properties
     */
    final class ServerLimits
    {
        /** The largest message the server takes, in bytes. A topic may set a lower limit. */
        public readonly int $maxMessageBytes;

        /** The largest frame body the server takes, in bytes. */
        public readonly int $maxFrameBytes;

        /** The most bytes in one transaction. */
        public readonly int $transactionMaxBytes;

        /** The most messages in one transaction. */
        public readonly int $transactionMaxMessages;

        /** How long an open transaction may last, in milliseconds. */
        public readonly int $transactionTimeoutMs;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $maxMessageBytes,
            int $maxFrameBytes,
            int $transactionMaxBytes,
            int $transactionMaxMessages,
            int $transactionTimeoutMs,
        ) {}
    }
}

namespace RatchetRelay\Messaging {

    /**
     * A message to publish: an id and a value. The value is any bytes: the application serializes
     * it.
     *
     * @strict-properties
     */
    final class Message
    {
        /** The id, which the server uses to drop a message it already has. */
        public readonly MessageId $id;

        /** The value, possibly empty. */
        public readonly string $value;

        public function __construct(MessageId $id, string $value) {}
    }

    /**
     * The 16-byte id of a message, which the server uses as its idempotency key: a message whose
     * id is already stored is not stored again. The caller chooses it, so a message sent again
     * after a failure keeps its id. Never all zeros.
     *
     * random() makes a new id. from() makes a stable id from the parts that identify the message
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
        public static function from(string ...$parts): MessageId {}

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
}

namespace RatchetRelay\Admin {

    use RatchetRelay\Client;
    use RatchetRelay\Messaging\MessageId;

    /**
     * The administration calls of a client. Type-hint this, not Admin, so that a test can pass a fake.
     */
    interface AdminInterface
    {
        /** Topics: create, read, change, drop and sample. */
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
         * or segment) is applied without a confirmation step: previewAlter() shows what it does.
         *
         * @throws \RatchetRelay\Exception\StaleVersionException when the settings changed since
         *         the TopicInfo the change was made from
         * @throws \RatchetRelay\Exception\ServerException with UnknownTopic
         */
        public function alter(TopicChange $change): AlterImpact;

        /** Reports what alter() would do, and changes nothing. */
        public function previewAlter(TopicChange $change): AlterImpact;

        /**
         * Drops a topic and its messages. A data group that loses its last topic goes with it.
         * A drop cannot be undone.
         *
         * @throws \RatchetRelay\Exception\ServerException with UnknownTopic
         */
        public function drop(string $name): DropImpact;

        /** Reports what drop() would remove, and changes nothing. */
        public function previewDrop(string $name): DropImpact;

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
         * @throws \RatchetRelay\Exception\ServerException with UnknownTopic, or Limit when the
         *         key and headers alone pass the budget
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

        public function alter(TopicChange $change): AlterImpact {}

        public function previewAlter(TopicChange $change): AlterImpact {}

        public function drop(string $name): DropImpact {}

        public function previewDrop(string $name): DropImpact {}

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
        public readonly ?int $partitions;
        public readonly ?int $maxMessageBytes;
        public readonly ?int $segmentBytes;
        public readonly ?Retention $retention;
        public readonly Encryption $encryption;

        /** The data group the topic joins, or makes when $createGroup is true. */
        public readonly ?string $group;

        /** Whether the create makes the data group. */
        public readonly bool $createGroup;

        /** @var array<int, string> */
        public readonly array $extensions;

        /**
         * @param int|null $partitions 1 or more. It cannot be changed later
         * @param int|null $maxMessageBytes the largest message, 1 or more
         * @param int|null $segmentBytes the size of a log segment file, 1 or more
         * @param string|null $group a data group that exists. null is the default group. The
         *        group of a topic cannot be changed later
         * @param bool $createGroup make the group with the topic. It needs a group name
         * @param array<int, string> $extensions the extensions to enable with the topic, at most
         *        8, no name twice
         * @throws \ValueError for a value out of range, createGroup without a group, or a bad
         *         list of extensions
         */
        public function __construct(
            ?int $partitions = null,
            ?int $maxMessageBytes = null,
            ?int $segmentBytes = null,
            ?Retention $retention = null,
            Encryption $encryption = Encryption::ServerDefault,
            ?string $group = null,
            bool $createGroup = false,
            array $extensions = [],
        ) {}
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
        /** The time in milliseconds. null for forever() and serverDefault(). */
        public readonly ?int $milliseconds;

        public readonly bool $forever;

        public readonly bool $serverDefault;

        private function __construct() {}

        /** @throws \ValueError when it is not 1 or more */
        public static function ofMillis(int $milliseconds): Retention {}

        public static function forever(): Retention {}

        public static function serverDefault(): Retention {}
    }

    /**
     * The settings of a topic and a snapshot of its size.
     *
     * @strict-properties
     */
    final class TopicInfo
    {
        public readonly string $name;
        public readonly int $id;

        /** The data group of the topic: "default" for the default group. */
        public readonly string $group;

        public readonly int $partitions;
        public readonly int $maxMessageBytes;
        public readonly int $segmentBytes;

        /** A time or for ever, never the server default. */
        public readonly Retention $retention;

        /** The messages held now: a snapshot, not exact. */
        public readonly int $messageCount;

        public readonly bool $encrypted;

        /** Starts at 1 and goes up with each change of the settings. */
        public readonly int $settingsVersion;

        /** Starts at 1 and goes up with each change of the extensions. */
        public readonly int $extensionVersion;

        /** @var array<int, string> the enabled extensions */
        public readonly array $extensions;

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
    }

    /**
     * A change of topic settings, made from the TopicInfo that was read: the server refuses it
     * when the settings changed since. Every setting left null stays as it is.
     *
     * @strict-properties
     */
    final class TopicChange
    {
        /** The name of the topic. */
        public readonly string $topic;

        /** The settings version the change was made from. */
        public readonly int $expectedVersion;

        public readonly ?Retention $retention;
        public readonly ?int $maxMessageBytes;
        public readonly ?int $segmentBytes;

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
    }

    /**
     * A change of the enabled extensions of a topic, made from the TopicInfo that was read.
     *
     * @strict-properties
     */
    final class ExtensionChange
    {
        /** The name of the topic. */
        public readonly string $topic;

        /** The extension version the change was made from. */
        public readonly int $expectedVersion;

        /** @var array<int, string> */
        public readonly array $enable;

        /** @var array<int, string> */
        public readonly array $disable;

        /**
         * @param array<int, string> $enable at most 8 names
         * @param array<int, string> $disable at most 8 names
         * @throws \ValueError for no name at all, a bad name, or a name given twice
         */
        public function __construct(TopicInfo $topic, array $enable = [], array $disable = []) {}
    }

    /** A setting of a topic that alter() can change. */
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
    final class AlterImpact
    {
        public readonly int $topicId;

        /** The settings version after the change. For a preview, the current one. */
        public readonly int $settingsVersion;

        /** @var array<int, TopicSetting> the settings whose value changes */
        public readonly array $changed;

        /** @var array<int, TopicSetting> the changed settings that take something away */
        public readonly array $reductions;

        public readonly Retention $oldRetention;
        public readonly Retention $newRetention;
        public readonly int $oldMaxMessageBytes;
        public readonly int $newMaxMessageBytes;
        public readonly int $oldSegmentBytes;
        public readonly int $newSegmentBytes;

        /** The segment files the next retention pass removes. 0 unless the retention is cut. */
        public readonly int $removedFiles;

        public readonly int $removedBytes;
        public readonly int $removedMessages;

        /**
         * Whether the node that answered read the files of the topic. When false, the three
         * removed counts are 0 because they were not measured.
         */
        public readonly bool $measured;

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
    }

    /**
     * What a drop of a topic removed, or would remove. The counts are a snapshot.
     *
     * @strict-properties
     */
    final class DropImpact
    {
        public readonly int $topicId;
        public readonly int $partitions;
        public readonly int $messageCount;

        /** The size of the files of the topic. */
        public readonly int $bytes;

        /** The ACL rules whose topic pattern is exactly the name: the drop removes them. */
        public readonly int $aclRules;

        public readonly int $activeConsumers;
        public readonly int $cursors;

        /** The open transactions with messages for the topic: the drop rolls them back. */
        public readonly int $stagedTransactions;

        /** The prepared transactions with messages for the topic: the drop aborts them. */
        public readonly int $preparedTransactions;

        /** The data group that goes with the topic, because the topic was its last one. */
        public readonly ?string $droppedGroup;

        public readonly int $droppedGroupBytes;

        /**
         * Whether the node that answered read the counts. When false, messageCount, bytes,
         * activeConsumers, cursors, the two transaction counts and droppedGroupBytes are 0
         * because they were not measured.
         */
        public readonly bool $measured;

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
            ?string $droppedGroup,
            int $droppedGroupBytes,
            bool $measured,
        ) {}
    }

    /**
     * What a change of extensions did, or would do.
     *
     * @strict-properties
     */
    final class ExtensionImpact
    {
        public readonly int $topicId;

        /** The extension version after the change. For a preview, the current one. */
        public readonly int $extensionVersion;

        /** The extensions the change enables that were not enabled. */
        public readonly int $added;

        /** The extensions the change disables that were enabled. */
        public readonly int $removed;

        /** The extensions enabled on the topic after the change. */
        public readonly int $enabledCount;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $topicId,
            int $extensionVersion,
            int $added,
            int $removed,
            int $enabledCount,
        ) {}
    }

    /**
     * One message of a topic, read with Topics::sample().
     *
     * @strict-properties
     */
    final class SampledMessage
    {
        /** The position of the message in the topic. */
        public readonly int $sequence;

        /** When the message was committed, to the microsecond, in UTC. */
        public readonly \DateTimeImmutable $commitTime;

        public readonly MessageId $messageId;

        /** The value. null when it was left out because it did not fit in the budget. */
        public readonly ?string $value;

        /** The size of the value in bytes, also when $value is null. */
        public readonly int $valueSize;

        /** The schema version an extension stamped on the message, 0 for none. */
        public readonly int $schemaVersion;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $sequence,
            \DateTimeImmutable $commitTime,
            MessageId $messageId,
            ?string $value,
            int $valueSize,
            int $schemaVersion,
        ) {}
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
        public readonly int $version;

        /** @var array<int, AclRule> in table order */
        public readonly array $rules;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $version,
            array $rules,
        ) {}
    }

    /**
     * One ACL rule: what a principal may do on topics. A pattern is a value, or a prefix that
     * ends in "*".
     *
     * @strict-properties
     */
    final class AclRule
    {
        public readonly string $principalPattern;
        public readonly string $topicPattern;

        /** @var array<int, AclAction> */
        public readonly array $actions;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            string $principalPattern,
            string $topicPattern,
            array $actions,
        ) {}
    }

    /** What an ACL rule allows. */
    enum AclAction
    {
        /** Send messages to the topic. */
        case Publish;

        /** Subscribe to the topic and sample it. */
        case Consume;

        /** Create, alter and drop the topic, and change its rules. */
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
    }

    /**
     * The answer of an extension op.
     *
     * @strict-properties
     */
    final class ExtensionReply
    {
        /** 0 for success, else the code of the op. */
        public readonly int $code;

        /** The reason, set only when the code is not 0. */
        public readonly string $text;

        /** The reply, in a form the extension defines. */
        public readonly string $body;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $code,
            string $text,
            string $body,
        ) {}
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
        /** The code the server sent, ErrorCode::Unknown for one this extension does not know. */
        public readonly ErrorCode $errorCode;

        /** The number the server sent, also for ErrorCode::Unknown. */
        public readonly int $rawCode;

        public function __construct(string $message, ErrorCode $errorCode, int $rawCode) {}

        /**
         * true for the codes the server marks as worth a retry: NoLeader, Busy, NotAccepting,
         * NotCaughtUp, MemberIsLeader, Forming and Founded.
         */
        public function isRetryable(): bool {}
    }

    /**
     * An extension of the topic refused a published message, for example rr_protobuf for a value
     * that is not valid under the schema of the topic. Never retryable: the same message is
     * refused again.
     */
    final class RejectedException extends RatchetException
    {
        /** The extension that refused the message, such as "rr_protobuf". */
        public readonly string $extension;

        /** The code of the extension, 1 or more. What it means depends on the extension. */
        public readonly int $extensionCode;

        /** The reason the extension gave, possibly empty. It never holds values of the message. */
        public readonly string $text;

        public function __construct(
            string $message,
            string $extension,
            int $extensionCode,
            string $text,
        ) {}

        public function isRetryable(): bool {}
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
        public readonly string $topicName;
        public readonly int $topicId;

        public function __construct(string $message, string $topicName, int $topicId) {}

        public function isRetryable(): bool {}
    }

    /**
     * The code of an error the server sent. A code this extension does not know is Unknown:
     * ServerException::$rawCode keeps its number.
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

        /** No leader is known. Retryable. */
        case NoLeader;

        /** The node is at its connection limit. */
        case TooManyConnections;

        /** The node cannot take the request now. Retryable. */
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
    }
}
