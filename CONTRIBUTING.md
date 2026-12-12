# Contributing

Contributions are welcome through pull requests to `main`. Nobody pushes to `main` directly.

## License of contributions

The extension is licensed under the Apache License, version 2.0 (`LICENSE`). There is no separate
agreement to sign: as section 5 of that license says, what you submit is licensed under it too.
You keep the copyright in your work.

## Issues

Report a bug or a feature request through the issue forms. Report a security problem privately,
through
[the security report form](https://github.com/ratchet-relay/ratchet-php-extension/security/advisories/new),
never in a public issue.

## Checks

Every pull request and the merge queue build the extension with warnings as errors and run every
test, on each supported PHP version, against a server and a `librr_client` built from the commit
in `.github/ratchet-server.ref`. A skipped test fails the run. CI also checks that
`ratchet_arginfo.h` matches `ratchet.stub.php`, checks `composer.json`, and checks that the
extension has dealt with every client change the server lists in `CLIENT-CHANGES.md`.

## Before you open a pull request

- Discuss a new class or method in an issue first. A change to the wire protocol or to
  `librr_client` starts in [ratchet-server](https://github.com/ratchet-relay/ratchet-server).
- Build and test against a local server as the README describes ("Install", "Developing"):
  `scripts/local-rrd.sh` starts one, then `make test`. Without a server the tests that need one
  are skipped, which CI does not accept.
- `ratchet.stub.php` is the source of the API. After a change to it, regenerate
  `ratchet_arginfo.h` with the newest supported PHP.
- Add tests (`tests/*.phpt`) for what you change.
- Keep a pull request to one change.
