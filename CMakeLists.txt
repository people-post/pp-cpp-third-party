cmake_minimum_required(VERSION 3.24)
project(pp-cpp-third-party VERSION 1.2.1 LANGUAGES C CXX)

# pp's own copies of the leaf libraries no module owns (pp-specs cpp-source-layout CS020): zlib, sqlite, qrcodegen,
# opus and googletest, each under its standard name (CS015). A build that already has one keeps its own, so the order
# things are added in does not matter. Provenance and local changes: UPSTREAM.json. This repository depends on nothing.

# Tests are this repository's own CI's: on as the top-level project, off inside another project's build (CS014).
option(PP_THIRD_PARTY_BUILD_TESTS "Build pp-cpp-third-party's tests" ${PROJECT_IS_TOP_LEVEL})

# The libraries' own options are plain variables here, which their option() and set(CACHE) honour.
set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
set(CMAKE_POLICY_DEFAULT_CMP0126 NEW)

include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PpThirdPartyZlib.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PpThirdPartySqlite.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PpThirdPartyQrcodegen.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PpThirdPartyOpus.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PpThirdPartyGoogletest.cmake)

if(PP_THIRD_PARTY_BUILD_TESTS)
  enable_testing()
  add_executable(pp_third_party_test tests/third_party_test.cpp)
  set_target_properties(pp_third_party_test PROPERTIES CXX_STANDARD 20 CXX_STANDARD_REQUIRED ON)
  target_link_libraries(pp_third_party_test PRIVATE ZLIB::ZLIB SQLite::SQLite3 qrcodegen Opus::opus GTest::gtest
                                                    GTest::gtest_main)
  include(GoogleTest)
  gtest_discover_tests(pp_third_party_test)
endif()
