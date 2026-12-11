# googletest (UPSTREAM.json): its own CMakeLists.txt, with gmock, built against the shared CRT on Windows, nothing
# installed: GTest::gtest, GTest::gtest_main, GTest::gmock, GTest::gmock_main. Skipped when the build already has one
# (CS015).
#
# Include it alone from a FILES_ONLY pin of this repository (docs/BUILD.md), or with the root. Its settings stay in a
# function, so they reach only its own folder.

function(_pp_third_party_add_googletest)
  set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
  set(CMAKE_POLICY_DEFAULT_CMP0126 NEW)
  if(TARGET GTest::gtest OR TARGET gtest)
    return()
  endif()

  set(gtest_force_shared_crt ON)
  set(gmock_force_shared_crt ON)
  set(BUILD_GMOCK ON)
  set(INSTALL_GTEST OFF)
  set(gtest_build_tests OFF)
  set(gtest_build_samples OFF)
  add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../googletest" "${CMAKE_CURRENT_BINARY_DIR}/googletest" EXCLUDE_FROM_ALL)
endfunction()
_pp_third_party_add_googletest()
