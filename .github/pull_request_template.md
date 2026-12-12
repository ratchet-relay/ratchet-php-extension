## What changed

<!-- What the change does and why. Name the issue it resolves, as "Fixes" followed by its number. -->

## How it was tested

<!-- The tests added or run, the PHP versions (ZTS or not), and the server commit they ran against. -->

## Checklist

- [ ] Tests cover the change, including its failure cases, and ran against a server (`scripts/local-rrd.sh`), not skipped.
- [ ] The build has no warnings.
- [ ] A change to `ratchet.stub.php` regenerates `ratchet_arginfo.h` with the newest supported PHP.
- [ ] A server change the extension follows moves `.github/ratchet-server.ref` and `.github/client-changes.reviewed`.
- [ ] A new class or method was agreed in an issue first.
