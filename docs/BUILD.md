# Building pp-cpp-third-party

## On its own

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

As the top-level project it builds its test (`PP_THIRD_PARTY_BUILD_TESTS`, on by default there).

## Inside another project

Add the repository's root at a release tag, with `pp_pin` and `pp_pin_make_available` (pp-cpp-common's
`cmake/PpFetchPin.cmake`), `FetchContent` or `add_subdirectory`:

```cmake
include(FetchContent)
FetchContent_Declare(pp_cpp_third_party
  GIT_REPOSITORY https://github.com/people-post/pp-cpp-third-party.git
  GIT_TAG v1.3.0)
FetchContent_MakeAvailable(pp_cpp_third_party)
target_link_libraries(your_target PRIVATE ZLIB::ZLIB SQLite::SQLite3)
```

### One library at a time

A build that needs only some of them includes their modules from a files-only pin, instead of adding the root:

```cmake
pp_pin(pp-cpp-third-party TAG v1.3.0)
pp_pin_make_available(pp-cpp-third-party FILES_ONLY)
pp_pin_source_dir(pp-cpp-third-party _tp)
include("${_tp}/cmake/PpThirdPartySqlite.cmake")       # SQLite::SQLite3
# include("${_tp}/cmake/PpThirdPartyZlib.cmake")       # ZLIB::ZLIB
# include("${_tp}/cmake/PpThirdPartyQrcodegen.cmake")  # qrcodegen (from v1.2.0)
# include("${_tp}/cmake/PpThirdPartyOpus.cmake")       # Opus::opus (from v1.3.0)
# include("${_tp}/cmake/PpThirdPartyGoogletest.cmake") # GTest::gtest, GTest::gmock (tests only)
```

Each module adds its library once, only if the build does not have it yet (under its standard or plain target name),
whoever includes it first; its settings stay inside it. Several repositories in one build can each include the modules
they need, in any order. The root includes all five.

What it needs and what it reads:

- **CMake** 3.24 or newer.
- **Languages:** C and C++ (`project()` must enable both).
- **Windows:** googletest is built against the shared C runtime (`gtest_force_shared_crt`); nothing else is set.
- **Options:** `PP_THIRD_PARTY_BUILD_TESTS` (default: on only as the top-level project). It sets googletest's own
  options as plain variables in its directory, and no cache value, definition or option outside its targets.
- **Opus's options:** its own (`OPUS_*`, Opus's `CMakeLists.txt`), at Opus's defaults, except that tests, programs
  and installing are off and `OPUS_PACKAGE_VERSION` is 1.5.2. A value a consumer sets before adding this repository
  or including the module is kept. Opus declares its other options in the cache, as its own build does.
- **What it adds:** each library unless the build already has it. zlib is skipped when `ZLIB::ZLIB`, `zlib` or
  `zlibstatic` exists; sqlite when `SQLite::SQLite3` or `sqlite3` does; qrcodegen when `qrcodegen` does; Opus when
  `Opus::opus` or `opus` does (a plain `opus` gets the `Opus::opus` name); googletest when `GTest::gtest` or `gtest`
  does.
  A consumer's own library must be visible where this repository is added (the same directory or a parent, or an
  `IMPORTED GLOBAL` target), or it is not seen and a second copy comes in.
- Every target is excluded from `all`: a consumer builds what it links.

CI's `consumer` job configures and builds [cmake/consumers/basic](../cmake/consumers/basic/CMakeLists.txt), a project that
has its own googletest, adds this repository, and links its zlib and sqlite; and
[cmake/consumers/sqlite-only](../cmake/consumers/sqlite-only/CMakeLists.txt),
[cmake/consumers/qrcodegen-only](../cmake/consumers/qrcodegen-only/CMakeLists.txt) and
[cmake/consumers/opus-only](../cmake/consumers/opus-only/CMakeLists.txt), which each include one module alone (the
Opus one also sets an Opus option first, and checks it is kept).
