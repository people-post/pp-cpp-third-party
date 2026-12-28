# A project that needs only SQLite: it includes that library's module alone (docs/BUILD.md), and gets no zlib, Opus or
# googletest. CI configures, builds and runs it.
#
#   cmake -S cmake/consumers/sqlite-only -B build-sqlite-only [-DPP_CPP_THIRD_PARTY_DIR=<checkout>]

cmake_minimum_required(VERSION 3.24)
project(pp_third_party_sqlite_only LANGUAGES C CXX)

get_filename_component(_default_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(PP_CPP_THIRD_PARTY_DIR "${_default_dir}" CACHE PATH "The pp-cpp-third-party checkout")
include("${PP_CPP_THIRD_PARTY_DIR}/cmake/PpThirdPartySqlite.cmake")
include("${PP_CPP_THIRD_PARTY_DIR}/cmake/PpThirdPartySqlite.cmake") # a second include changes nothing

foreach(_other zlib ZLIB::ZLIB opus Opus::opus gtest GTest::gtest)
  if(TARGET ${_other})
    message(FATAL_ERROR "the SQLite module alone brought ${_other}")
  endif()
endforeach()
if(DEFINED gtest_force_shared_crt OR DEFINED CMAKE_POLICY_DEFAULT_CMP0077)
  message(FATAL_ERROR "a module's settings reached the includer's scope")
endif()

add_executable(pp_third_party_sqlite_only main.c)
target_link_libraries(pp_third_party_sqlite_only PRIVATE SQLite::SQLite3)
