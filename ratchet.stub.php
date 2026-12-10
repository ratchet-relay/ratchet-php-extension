<?php

/**
 * The classes of the ratchet extension: the PHP client for Ratchet Server, built on librr_client.
 * This file is the API. The argument information of the extension is generated from it.
 *
 * Slice 1: connect, publish one message, the values and exceptions those need.
 * Slice 2: administration of topics, ACL rules and extensions.
 * Slice 3: the cluster: nodes, data groups, settings and founding.
 * Slice 4: the schemas of the rr_protobuf extension, on the server and compiled in PHP.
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

        /**
         * A shortcut for nodes()->list().
         *
         * @return array<int, NodeInfo>
         */
        public function listNodes(): array;

        /**
         * A shortcut for nodes()->health($node): the health of that one node, asked on a
         * connection of its own.
         */
        public function nodeHealth(\RatchetRelay\NodeAddress $node): NodeHealth;

        /**
         * A shortcut for groups()->list().
         *
         * @return array<int, DataGroupInfo>
         */
        public function listGroups(): array;

        /** A shortcut for settings()->get(). */
        public function getSettings(): ClusterSettings;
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

        public function listNodes(): array {}

        public function nodeHealth(\RatchetRelay\NodeAddress $node): NodeHealth {}

        public function listGroups(): array {}

        public function getSettings(): ClusterSettings {}
    }

    /**
     * The member nodes of a cluster. Type-hint this, not Nodes, so that a test can pass a fake.
     *
     * A node is named by its address as written in its certificate. A change is sent to the leader
     * and is never sent twice. After the leader accepted it, the call waits until the node list
     * shows the result, and throws ChangePendingException when that takes longer than the timeout:
     * the change may still finish.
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
     * to a group, see DataGroupInfo::$leader.
     *
     * @strict-properties
     */
    final class NodeInfo
    {
        /** The id the leader derived from the address. */
        public readonly int $id;

        public readonly NodeAddress $address;

        /** The node has a vote. */
        public readonly bool $voting;

        /** The node stays without a vote until it is promoted. */
        public readonly bool $readOnly;

        /** This is the node that answered. */
        public readonly bool $answeringNode;

        /** The health the answering node holds of this node. */
        public readonly NodeHealth $health;

        /** The age of that health report in milliseconds, null when the node never reported. */
        public readonly ?int $healthReportAgeMs;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            int $id,
            NodeAddress $address,
            bool $voting,
            bool $readOnly,
            bool $answeringNode,
            NodeHealth $health,
            ?int $healthReportAgeMs,
        ) {}
    }

    /**
     * The health of one node.
     *
     * @strict-properties
     */
    final class NodeHealth
    {
        public readonly HealthState $state;

        /**
         * Why the node is not Ok.
         *
         * @var array<int, HealthReason>
         */
        public readonly array $reasons;

        /** The reason bits this extension has no HealthReason for, 0 when there are none. */
        public readonly int $unknownReasonBits;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            HealthState $state,
            array $reasons,
            int $unknownReasonBits,
        ) {}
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
    }

    /**
     * The health of every member of a cluster, as one node knows it.
     *
     * @strict-properties
     */
    final class ClusterHealth
    {
        /**
         * The worst state among the members, in the order Ok, Degraded, Unknown, Unhealthy.
         * Unknown when there is no member.
         */
        public readonly HealthState $worstState;

        /**
         * The members, in the order of the node that answered.
         *
         * @var array<int, NodeInfo>
         */
        public readonly array $nodes;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            HealthState $worstState,
            array $nodes,
        ) {}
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
        public readonly string $name;

        /** The leader of the group, null when it is not known or the group is not hosted. */
        public readonly ?NodeInfo $leader;

        /**
         * Every member. Empty when the node that answered does not run the group.
         *
         * @var array<int, NodeInfo>
         */
        public readonly array $members;

        /**
         * The members with a vote.
         *
         * @var array<int, NodeInfo>
         */
        public readonly array $voters;

        /**
         * The members without a vote.
         *
         * @var array<int, NodeInfo>
         */
        public readonly array $learners;

        /** The topics in the group. 0 for the cluster group. */
        public readonly int $topicCount;

        /**
         * An upper bound of the bytes of the log of the group on the node that answered. 0 when
         * that node does not run the group.
         */
        public readonly int $txlogBytes;

        /** The zone the group is placed in, null for none. */
        public readonly ?string $zoneFilter;

        /**
         * The tags the group is placed by.
         *
         * @var array<int, string>
         */
        public readonly array $tagFilters;

        public readonly bool $clusterGroup;
        public readonly bool $defaultGroup;

        /** A voter is unhealthy or has no recent report, or no leader is known. */
        public readonly bool $degraded;

        /** The node that answered runs this group. When it does not, the members are not known. */
        public readonly bool $hostedByAnsweringNode;

        /** A leader transfer runs. Only the leader of the group knows. */
        public readonly bool $leaderTransferRunning;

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
        /** The value takes effect only after each node restarts. */
        public readonly bool $restartRequired;

        /** Makes a value by hand, for a test that fakes a server. */
        public function __construct(
            bool $restartRequired,
        ) {}
    }

    /**
     * The settings every node of a cluster shares. A cluster takes them when it is founded and
     * always holds a value for each.
     *
     * @strict-properties
     */
    final class ClusterSettings
    {
        /** The largest frame a node takes, in bytes. */
        public readonly int $maxFrameBytes;

        /** The appends a leader keeps in flight to one follower. */
        public readonly int $maxInflightAppends;

        /** The fewest voters a removal of a node may leave. */
        public readonly int $minVoters;

        /** The most data groups, the default one included. */
        public readonly int $maxGroups;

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
        public function show(string $topic, ?int $version = null): ?ProtobufSchema;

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

        public function show(string $topic, ?int $version = null): ?ProtobufSchema {}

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
        public readonly int $version;
        public readonly SchemaState $state;

        public function __construct(int $version, SchemaState $state) {}
    }

    /**
     * A version of the schema of a topic with its text.
     *
     * @strict-properties
     */
    final class ProtobufSchema
    {
        public readonly int $version;
        public readonly SchemaState $state;

        /** The full name of the root message. */
        public readonly string $rootMessage;

        /** @var array<string, string> file name to proto3 text, the root file first */
        public readonly array $files;

        /** @param array<string, string> $files */
        public function __construct(int $version, SchemaState $state, string $rootMessage, array $files) {}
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
        /** The full name of the root message: of the newest version, when there are several. */
        public readonly string $rootMessage;

        /**
         * @var array<int, int> the numbers of the versions a message may be valid for, oldest
         *      first. Empty after compile() and compileFiles(), which have no number
         */
        public readonly array $versions;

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
        public readonly ViolationCode $code;

        /** The number of the field the violation is about, 0 when it is about none. */
        public readonly int $field;

        /** @var array<int, int> the field numbers that open the levels under the root */
        public readonly array $path;

        /** The position in the message where the check failed. */
        public readonly int $offset;

        /** As the server words it, such as "unknown field 14 at path 3.1, offset 120". */
        public readonly string $text;

        /** @param array<int, int> $path */
        public function __construct(ViolationCode $code, int $field, array $path, int $offset, string $text) {}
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
        /**
         * The nodes that saved the member list.
         *
         * @var array<int, \RatchetRelay\NodeAddress>
         */
        public readonly array $committedNodes;

        public function __construct(string $message, array $committedNodes) {}

        public function isRetryable(): bool {}
    }

    /**
     * A leader transfer started but ended with another leader: another voter won, or the server
     * gave the transfer up. Always retryable.
     */
    final class LeaderTransferFailedException extends RatchetException
    {
        public readonly string $group;

        /** The node that leads now, null when no leader is known. It may change again. */
        public readonly ?\RatchetRelay\Cluster\NodeInfo $leader;

        public function __construct(string $message, string $group, ?\RatchetRelay\Cluster\NodeInfo $leader) {}

        public function isRetryable(): bool {}
    }

    /**
     * NodesInterface::add() found a node that does not wait to be founded: it holds a member
     * list, from a failed add, a removal or another cluster. Wipe its data folder and start it
     * again. Nothing was changed. Never retryable.
     */
    final class NodeHoldsMemberListException extends RatchetException
    {
        public readonly \RatchetRelay\NodeAddress $node;

        public function __construct(string $message, \RatchetRelay\NodeAddress $node) {}

        public function isRetryable(): bool {}
    }

    /**
     * A typed call of an extension, such as a ProtobufSchemasInterface method, got a code that is
     * not 0 from the extension. Retryable for the codes that say so: for rr_protobuf, a conflict
     * and a node that does not lead.
     */
    final class ExtensionCommandException extends RatchetException
    {
        /** The extension, such as "rr_protobuf". */
        public readonly string $extension;

        /** The op, such as "register". */
        public readonly string $op;

        /** The code of the extension: for rr_protobuf, a ProtobufSchemasInterface::CODE_ value. */
        public readonly int $commandCode;

        /** The reason the extension gave, which may be empty. */
        public readonly string $text;

        public function __construct(string $message, string $extension, string $op, int $commandCode, string $text) {}

        public function isRetryable(): bool {}
    }

    /**
     * A schema does not compile. Never retryable. The position is in sourceFile, sourceLine and
     * sourceColumn: file and line are, as in every exception, where it was thrown.
     */
    final class SchemaCompileException extends RatchetException
    {
        /** The name of the file the error is in, null when it is in none. */
        public readonly ?string $sourceFile;

        /** The line in the file, from 1, or 0 when the error has no position. */
        public readonly int $sourceLine;

        /** The column in the line, from 1, or 0 when the error has no position. */
        public readonly int $sourceColumn;

        /** The name or the text the error is about, which may be empty. */
        public readonly string $subject;

        /** What is wrong, in fixed words. */
        public readonly string $reason;

        public function __construct(string $message, ?string $sourceFile, int $sourceLine, int $sourceColumn, string $subject, string $reason) {}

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
