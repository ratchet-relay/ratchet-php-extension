--TEST--
The exception classes and isRetryable()
--EXTENSIONS--
ratchet
--FILE--
<?php
use RatchetRelay\Exception\{ConnectionException, ErrorCode, RatchetException, RejectedException, ServerException, TlsException};

var_dump(is_subclass_of(RatchetException::class, RuntimeException::class));
var_dump((new ReflectionClass(RatchetException::class))->isAbstract());
var_dump((new ConnectionException('c'))->isRetryable(), (new TlsException('t'))->isRetryable());

$retryable = [];

foreach (ErrorCode::cases() as $case) {
    $e = new ServerException('s', $case, 0);

    if ($e->isRetryable()) {
        $retryable[] = $case->name;
    }
}

echo count(ErrorCode::cases()), ' cases, retryable: ', implode(' ', $retryable), "\n";

$e = new ServerException('refused', ErrorCode::Denied, 2);
var_dump($e instanceof RatchetException, $e->getMessage(), $e->errorCode(), $e->rawCode());

$e = new RejectedException('rejected', 'rr_protobuf', 3, 'not valid');
var_dump($e->getMessage(), $e->extension(), $e->extensionCode(), $e->text(), $e->isRetryable());
?>
--EXPECT--
bool(true)
bool(true)
bool(true)
bool(false)
44 cases, retryable: NoLeader Busy NotAccepting NotCaughtUp MemberIsLeader Forming Founded Stopping
bool(true)
string(7) "refused"
enum(RatchetRelay\Exception\ErrorCode::Denied)
int(2)
string(8) "rejected"
string(11) "rr_protobuf"
int(3)
string(9) "not valid"
bool(false)
