# A project that needs only the Opus codec: it includes that library's module alone (docs/BUILD.md), and gets no zlib,
# sqlite, qrcodegen or googletest. An Opus option it sets first is kept, and its own testing (include(CTest)) brings
# no Opus tests. CI configures, builds and runs it.
#
#   cmake -S cmake/consumers/opus-only -B build-opus-only [-DPP_CPP_THIRD_PARTY_DIR=<checkout>]

cmake_minimum_required(VERSION 3.24)
project(pp_third_party_opus_only LANGUAGES C)

get_filename_component(_default_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(PP_CPP_THIRD_PARTY_DIR "${_default_dir}" CACHE PATH "The pp-cpp-third-party checkout")
include(CTest) # the consumer's own tests: BUILD_TESTING on

# The consumer's own value, set before the module: kept (the module's default is OFF).
set(OPUS_BUILD_PROGRAMS ON)
include("${PP_CPP_THIRD_PARTY_DIR}/cmake/PpThirdPartyOpus.cmake")
include("${PP_CPP_THIRD_PARTY_DIR}/cmake/PpThirdPartyOpus.cmake") # a second include changes nothing

foreach(_other zlib ZLIB::ZLIB sqlite3 SQLite::SQLite3 qrcodegen gtest GTest::gtest)
  if(TARGET ${_other})
    message(FATAL_ERROR "the Opus module alone brought ${_other}")
  endif()
endforeach()

if(NOT TARGET opus_demo)
  message(FATAL_ERROR "the Opus module replaced the consumer's OPUS_BUILD_PROGRAMS")
endif()
get_directory_property(_opus_tests DIRECTORY "${PP_CPP_THIRD_PARTY_DIR}/opus" TESTS)
if(_opus_tests)
  message(FATAL_ERROR "the Opus module registered Opus's tests in the consumer's build: ${_opus_tests}")
endif()
if(NOT BUILD_TESTING)
  message(FATAL_ERROR "the Opus module turned the consumer's BUILD_TESTING off")
endif()
foreach(_setting OPUS_BUILD_TESTING OPUS_PACKAGE_VERSION CMAKE_POLICY_DEFAULT_CMP0077)
  if(DEFINED ${_setting})
    message(FATAL_ERROR "a module's settings reached the includer's scope: ${_setting}")
  endif()
endforeach()

add_executable(pp_third_party_opus_only main.c)
target_link_libraries(pp_third_party_opus_only PRIVATE Opus::opus)
