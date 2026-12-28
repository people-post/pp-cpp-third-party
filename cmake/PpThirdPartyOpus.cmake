# Opus (UPSTREAM.json): its own CMakeLists.txt, with Opus's own defaults for the codec (floating point, intrinsics,
# hardening), nothing installed and no tests or programs: static library `opus`, Opus::opus. Skipped when the build
# already has one (CS015).
#
# A value a consumer sets before including this (any OPUS_* option) is kept: the defaults below are plain variables
# set only when not defined, and Opus's option() honours them (CMP0077, CMP0126 NEW). DEEP_PLC, DRED and OSCE need
# model weights the tagged tree does not carry, and stay off.
#
# Include it alone from a FILES_ONLY pin of this repository (docs/BUILD.md), or with the root. Its settings stay in a
# function, so they reach only its own folder.

function(_pp_third_party_add_opus)
  set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
  set(CMAKE_POLICY_DEFAULT_CMP0126 NEW)
  if(TARGET Opus::opus)
    return()
  endif()
  if(TARGET opus) # a plain one: linked under the standard name too
    add_library(Opus::opus ALIAS opus)
    return()
  endif()

  # The tree has no .git for Opus to describe its version from: say it, as an upstream tarball's package_version
  # would. It moves with opus/ and its UPSTREAM.json entry.
  if(NOT DEFINED OPUS_PACKAGE_VERSION)
    set(OPUS_PACKAGE_VERSION 1.5.2)
  endif()
  foreach(_pp_opus_off OPUS_BUILD_TESTING OPUS_BUILD_PROGRAMS OPUS_INSTALL_PKG_CONFIG_MODULE
                       OPUS_INSTALL_CMAKE_CONFIG_MODULE)
    if(NOT DEFINED ${_pp_opus_off})
      set(${_pp_opus_off} OFF)
    endif()
  endforeach()
  # Opus registers its tests when the consumer's BUILD_TESTING is on (include(CTest)); its programs are never built
  # here, so they would only fail. Its tests come only with OPUS_BUILD_TESTING.
  if(NOT OPUS_BUILD_TESTING)
    set(BUILD_TESTING OFF)
  endif()
  add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../opus" "${CMAKE_CURRENT_BINARY_DIR}/opus" EXCLUDE_FROM_ALL)
endfunction()
_pp_third_party_add_opus()
