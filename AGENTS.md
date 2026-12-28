# Agent guide for pp-cpp-third-party

Read the [common agent guide](https://github.com/people-post/pp-specs/blob/main/agents/COMMON.md) first. This file adds
what is specific to this repository.

## What this repository is

pp's copies of the leaf libraries no pp module owns: zlib, SQLite, the QR code generator, Opus and googletest, each
under its standard target names (`ZLIB::ZLIB`, `SQLite::SQLite3`, `qrcodegen`, `Opus::opus`, `GTest::*`). It holds
only plumbing. A library that is part of one module's job, or needs a patch for one module, lives in that module's
repository instead (pp-specs cpp-source-layout CS020).

## What it builds on

Nothing: it pins no other repository.

## Docs

- [README.md](README.md): the libraries, their versions and targets, how to change one, the release flow.
- [docs/BUILD.md](docs/BUILD.md): adding the whole repository or one library's module (`cmake/PpThirdParty*.cmake`).
- [UPSTREAM.json](UPSTREAM.json): each library's upstream tag and commit, license and local changes.

## Build, test and checks

```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
./scripts/check_format.sh          # clang-format 23.1.5; only this repository's own sources
python3 scripts/check_third_party_notices.py   # THIRD_PARTY_NOTICES.md in step with UPSTREAM.json
```

CI builds and tests on Linux, Windows and macOS, and builds `cmake/consumers/basic`, `cmake/consumers/sqlite-only`,
`cmake/consumers/qrcodegen-only` and `cmake/consumers/opus-only`.

## Rules here

- **A build that already has a library keeps it.** Each module adds its library only when its standard target is not
  there yet; after zlib is added, a later `find_package(ZLIB)` lands on it (`CMAKE_FIND_PACKAGE_REDIRECTS_DIR`). Keep
  each module's settings inside a function, so nothing leaks into the including directory.
- **SQLite's version and compile options are the format of databases on users' devices.** A change to either is its
  own release and is called out in its notes. Opus's are the sound its codec makes, and are treated the same way.
- **A new library version** replaces the folder with the upstream tree, reapplies only the local changes
  `UPSTREAM.json` lists (zlib's `zutil.h` `fdopen` fix is needed by newer macOS SDKs), and updates the test's version
  check. Diff the old and new trees in full: a truncated diff once hid that fix.
- **The libraries are not formatted;** only this repository's own CMake, tests and scripts are.

## Common tasks

| Task | Where to look |
|------|---------------|
| Update a library | its folder, `UPSTREAM.json`, `tests/`, README "Changing a library" |
| Change a library's build | `cmake/PpThirdParty<Name>.cmake` |
| Change what a consumer sees | [docs/BUILD.md](docs/BUILD.md), `cmake/consumers/` |
| Release | README: version bump last, tag the green merge commit |
