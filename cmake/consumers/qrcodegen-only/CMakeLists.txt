# A project that needs only the QR code generator: it includes that library's module alone (docs/BUILD.md), and gets
# no zlib, sqlite, Opus or googletest. CI configures, builds and runs it.
#
#   cmake -S cmake/consumers/qrcodegen-only -B build-qrcodegen-only [-DPP_CPP_THIRD_PARTY_DIR=<checkout>]

cmake_minimum_required(VERSION 3.24)
project(pp_third_party_qrcodegen_only LANGUAGES CXX)

get_filename_component(_default_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(PP_CPP_THIRD_PARTY_DIR "${_default_dir}" CACHE PATH "The pp-cpp-third-party checkout")
include("${PP_CPP_THIRD_PARTY_DIR}/cmake/PpThirdPartyQrcodegen.cmake")
include("${PP_CPP_THIRD_PARTY_DIR}/cmake/PpThirdPartyQrcodegen.cmake") # a second include changes nothing

foreach(_other zlib ZLIB::ZLIB sqlite3 SQLite::SQLite3 opus Opus::opus gtest GTest::gtest)
  if(TARGET ${_other})
    message(FATAL_ERROR "the qrcodegen module alone brought ${_other}")
  endif()
endforeach()

add_executable(pp_third_party_qrcodegen_only main.cpp)
target_link_libraries(pp_third_party_qrcodegen_only PRIVATE qrcodegen)
