# pp-cpp-third-party

People Post's own copies of the leaf libraries that no pp module owns: **zlib**, **sqlite**, **qrcodegen**, **opus**
and **googletest**
([pp-specs cpp-source-layout CS020](https://github.com/people-post/pp-specs/blob/main/programs/cpp-source-layout/DECISIONS.md)).
A library that is part of a module's job lives with that module instead; this repository holds only plumbing, and
depends on nothing.

| Library | Version | Targets | License |
| --- | --- | --- | --- |
| zlib | 1.3 | `zlib`, `ZLIB::ZLIB` | zlib ([zlib/LICENSE](zlib/LICENSE)) |
| SQLite | 3.53.3 (amalgamation) | `sqlite3`, `SQLite::SQLite3` | public domain ([sqlite/PUBLIC-DOMAIN.txt](sqlite/PUBLIC-DOMAIN.txt)) |
| QR Code generator (Project Nayuki, C++) | 1.8.0 | `qrcodegen` (`#include <qrcodegen.hpp>`) | MIT ([qrcodegen/LICENSE](qrcodegen/LICENSE)) |
| Opus | 1.5.2 | `opus`, `Opus::opus` (`#include <opus.h>`) | BSD-3-Clause ([opus/COPYING](opus/COPYING); patents: [opus/LICENSE_PLEASE_READ.txt](opus/LICENSE_PLEASE_READ.txt)) |
| googletest | 1.14.0 | `GTest::gtest`, `GTest::gtest_main`, `GTest::gmock`, `GTest::gmock_main` | BSD-3-Clause ([googletest/LICENSE](googletest/LICENSE)) |

Each library is its own target under its standard name (CS015). A build that already has one (its own copy, or a
`find_package` result) keeps it, and this repository adds only the others, so the order things are added in does not
matter. After zlib is added here, a later `find_package(ZLIB)` (curl's, FreeType's) lands on it through
`CMAKE_FIND_PACKAGE_REDIRECTS_DIR` instead of finding a second zlib.

[UPSTREAM.json](UPSTREAM.json) records each library's version, upstream tag and commit, license and local changes.

## Use

Pin it and add it, or include only the libraries a build needs, one module each ([docs/BUILD.md](docs/BUILD.md)),
then link the standard names:

```cmake
target_link_libraries(your_target PRIVATE ZLIB::ZLIB SQLite::SQLite3)
```

## Changing a library

- **A new version** replaces the library's folder with the upstream tag's tree (minus the local changes UPSTREAM.json
  lists), updates UPSTREAM.json, THIRD_PARTY_NOTICES.md and the test's version check, and is a release of its own whose
  notes say what changed.
  SQLite's version and options are the format of databases on users' devices, and Opus's are the sound its codec
  makes: a change to either is called out.
- **A patch pp needs for one module** means the library moves to that module's repository (CS020).

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

CI builds and tests on Ubuntu 24.04, Windows 2022 and macOS 15, and builds a minimal consumer
([cmake/consumers/basic](cmake/consumers/basic/CMakeLists.txt)) and one module alone for SQLite, qrcodegen and
Opus ([cmake/consumers/](cmake/consumers/)).

Release flow: land on `main`. A release bumps the version (`project(… VERSION)` in [CMakeLists.txt](CMakeLists.txt)) as
the last commit of the PR; once every check of that PR has passed, its merge commit on `main` is tagged `vX.Y.Z`.

## License

This repository's own files (the CMake, tests and scripts) are MIT ([LICENSE](LICENSE)). Each library keeps its own
license, in its folder. [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) gathers them, with what pp changed, for a
product to ship; `scripts/check_third_party_notices.py` (pp-cpp-common's canonical check) keeps it in step with
UPSTREAM.json (pp-specs cpp-source-layout CS023).
