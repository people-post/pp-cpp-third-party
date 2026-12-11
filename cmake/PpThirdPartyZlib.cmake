# zlib (UPSTREAM.json): a static library `zlib`, ZLIB::ZLIB. Built the way zlib's own CMakeLists.txt builds it, with
# what it would add to its directory set on the target instead. Skipped when the build already has a zlib (CS015).
#
# Include it alone from a FILES_ONLY pin of this repository (docs/BUILD.md), or with the root. Its settings stay in a
# function, so they reach only its own folder.

function(_pp_third_party_add_zlib)
  set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
  set(CMAKE_POLICY_DEFAULT_CMP0126 NEW)
  if(TARGET ZLIB::ZLIB OR TARGET zlib OR TARGET zlibstatic)
    return()
  endif()

  set(_pp_zlib_src "${CMAKE_CURRENT_LIST_DIR}/../zlib")
  cmake_path(NORMAL_PATH _pp_zlib_src)
  set(_pp_zlib_bin "${CMAKE_CURRENT_BINARY_DIR}/zlib")

  include(CheckTypeSize)
  include(CheckFunctionExists)
  include(CheckIncludeFile)
  include(CMakePushCheckState)
  cmake_push_check_state(RESET)
  check_include_file(sys/types.h PP_ZLIB_HAVE_SYS_TYPES_H)
  check_include_file(stdint.h PP_ZLIB_HAVE_STDINT_H)
  check_include_file(stddef.h PP_ZLIB_HAVE_STDDEF_H)
  # zlib's CMakeLists.txt: off64_t (looked for with _LARGEFILE64_SOURCE) → _LARGEFILE64_SOURCE=1; no fseeko → NO_FSEEKO;
  # unistd.h → Z_HAVE_UNISTD_H in zconf.h.
  set(CMAKE_REQUIRED_DEFINITIONS -D_LARGEFILE64_SOURCE=1)
  foreach(_h SYS_TYPES_H STDINT_H STDDEF_H)
    if(PP_ZLIB_HAVE_${_h})
      list(APPEND CMAKE_REQUIRED_DEFINITIONS -DHAVE_${_h})
    endif()
  endforeach()
  check_type_size(off64_t PP_ZLIB_OFF64_T)
  set(CMAKE_REQUIRED_DEFINITIONS)
  check_function_exists(fseeko PP_ZLIB_HAVE_FSEEKO)
  check_include_file(unistd.h Z_HAVE_UNISTD_H)
  cmake_pop_check_state()

  # zconf.h comes from zconf.h.cmakein, as zlib's CMakeLists.txt makes it (its tree's own zconf.h is not kept: UPSTREAM.json).
  set(Z_PREFIX "")
  configure_file("${_pp_zlib_src}/zconf.h.cmakein" "${_pp_zlib_bin}/zconf.h" @ONLY)

  add_library(zlib STATIC
    "${_pp_zlib_src}/adler32.c" "${_pp_zlib_src}/compress.c" "${_pp_zlib_src}/crc32.c" "${_pp_zlib_src}/deflate.c"
    "${_pp_zlib_src}/gzclose.c" "${_pp_zlib_src}/gzlib.c" "${_pp_zlib_src}/gzread.c" "${_pp_zlib_src}/gzwrite.c"
    "${_pp_zlib_src}/inflate.c" "${_pp_zlib_src}/infback.c" "${_pp_zlib_src}/inftrees.c" "${_pp_zlib_src}/inffast.c"
    "${_pp_zlib_src}/trees.c" "${_pp_zlib_src}/uncompr.c" "${_pp_zlib_src}/zutil.c")
  target_include_directories(zlib PUBLIC "$<BUILD_INTERFACE:${_pp_zlib_bin}>" "$<BUILD_INTERFACE:${_pp_zlib_src}>")
  if(HAVE_PP_ZLIB_OFF64_T)
    target_compile_definitions(zlib PRIVATE _LARGEFILE64_SOURCE=1)
  endif()
  if(NOT PP_ZLIB_HAVE_FSEEKO)
    target_compile_definitions(zlib PRIVATE NO_FSEEKO)
  endif()
  if(MSVC)
    target_compile_definitions(zlib PRIVATE _CRT_SECURE_NO_DEPRECATE _CRT_NONSTDC_NO_DEPRECATE)
  endif()
  if(UNIX)
    set_target_properties(zlib PROPERTIES OUTPUT_NAME z)
  endif()
  add_library(ZLIB::ZLIB ALIAS zlib)

  # A later find_package(ZLIB) (curl's, FreeType's, libpng's) lands on this zlib, not a second one (CS015).
  file(WRITE "${CMAKE_FIND_PACKAGE_REDIRECTS_DIR}/zlib-config.cmake"
    "set(ZLIB_FOUND TRUE)\nset(ZLIB_LIBRARIES ZLIB::ZLIB)\nset(ZLIB_LIBRARY ZLIB::ZLIB)\n"
    "set(ZLIB_INCLUDE_DIRS \"${_pp_zlib_bin};${_pp_zlib_src}\")\nset(ZLIB_INCLUDE_DIR \"${_pp_zlib_bin};${_pp_zlib_src}\")\n"
    "set(ZLIB_VERSION_STRING 1.3)\nset(ZLIB_VERSION 1.3)\n")
  file(WRITE "${CMAKE_FIND_PACKAGE_REDIRECTS_DIR}/zlib-config-version.cmake"
    "set(PACKAGE_VERSION 1.3)\nset(PACKAGE_VERSION_COMPATIBLE TRUE)\n"
    "if(PACKAGE_FIND_VERSION STREQUAL PACKAGE_VERSION)\n  set(PACKAGE_VERSION_EXACT TRUE)\nendif()\n")
endfunction()
_pp_third_party_add_zlib()
