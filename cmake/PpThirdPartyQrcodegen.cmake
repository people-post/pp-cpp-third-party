# QR Code generator (UPSTREAM.json): Project Nayuki's C++ library as a static library `qrcodegen`, unpatched. Include
# `<qrcodegen.hpp>`; the API is `qrcodegen::QrCode`. Skipped when the build already has one (CS015).
#
# Include it alone from a FILES_ONLY pin of this repository (docs/BUILD.md), or with the root. Its settings stay in a
# function, so they reach only its own folder.

function(_pp_third_party_add_qrcodegen)
  if(TARGET qrcodegen)
    return()
  endif()

  set(_pp_qrcodegen_src "${CMAKE_CURRENT_LIST_DIR}/../qrcodegen")
  cmake_path(NORMAL_PATH _pp_qrcodegen_src)

  add_library(qrcodegen STATIC "${_pp_qrcodegen_src}/qrcodegen.cpp")
  target_include_directories(qrcodegen PUBLIC "$<BUILD_INTERFACE:${_pp_qrcodegen_src}>")
  target_compile_features(qrcodegen PUBLIC cxx_std_11)
  set_target_properties(qrcodegen PROPERTIES POSITION_INDEPENDENT_CODE ON)
endfunction()
_pp_third_party_add_qrcodegen()
