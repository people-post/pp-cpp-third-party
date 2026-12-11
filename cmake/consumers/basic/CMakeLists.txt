# A minimal project that adds pp-cpp-third-party the documented way (docs/BUILD.md), after its own googletest, as a
# project outside pp would (pp-specs cpp-source-layout CS019). CI configures and builds it.
#
#   cmake -S cmake/consumers/basic -B build-consumer [-DPP_CPP_THIRD_PARTY_DIR=<checkout>]

cmake_minimum_required(VERSION 3.24)
project(pp_third_party_consumer LANGUAGES C CXX)

# The consumer's own googletest, there before pp-cpp-third-party: it is kept, and no second one comes in.
include(FetchContent)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_Declare(googletest GIT_REPOSITORY https://github.com/google/googletest.git GIT_TAG v1.14.0)
FetchContent_MakeAvailable(googletest)
get_target_property(_consumer_gtest_dir gtest SOURCE_DIR)

get_filename_component(_default_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../.." ABSOLUTE)
set(PP_CPP_THIRD_PARTY_DIR "${_default_dir}" CACHE PATH "The pp-cpp-third-party checkout to add")
add_subdirectory("${PP_CPP_THIRD_PARTY_DIR}" pp-cpp-third-party)

if(TARGET pp_third_party_test)
  message(FATAL_ERROR "pp-cpp-third-party added its tests inside another project's build")
endif()
get_target_property(_gtest_dir gtest SOURCE_DIR)
if(NOT _gtest_dir STREQUAL _consumer_gtest_dir)
  message(FATAL_ERROR "pp-cpp-third-party replaced the consumer's googletest")
endif()

# A later find_package(ZLIB) lands on pp-cpp-third-party's zlib.
find_package(ZLIB REQUIRED)

add_executable(pp_third_party_consumer main.cpp)
target_link_libraries(pp_third_party_consumer PRIVATE ${ZLIB_LIBRARIES} SQLite::SQLite3)
