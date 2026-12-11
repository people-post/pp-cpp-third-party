# SQLite (UPSTREAM.json): the amalgamation as a static library `sqlite3`, SQLite::SQLite3, with the options pp's
# apps have built it with (a change to them is a release of its own: it is the format of databases on users' devices).
# Skipped when the build already has one (CS015).
#
# Include it alone from a FILES_ONLY pin of this repository (docs/BUILD.md), or with the root. Its settings stay in a
# function, so they reach only its own folder.

function(_pp_third_party_add_sqlite)
  set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
  set(CMAKE_POLICY_DEFAULT_CMP0126 NEW)
  if(TARGET SQLite::SQLite3 OR TARGET sqlite3)
    return()
  endif()

  set(_pp_sqlite_src "${CMAKE_CURRENT_LIST_DIR}/../sqlite")
  cmake_path(NORMAL_PATH _pp_sqlite_src)

  add_library(sqlite3 STATIC "${_pp_sqlite_src}/sqlite3.c")
  target_include_directories(sqlite3 PUBLIC "$<BUILD_INTERFACE:${_pp_sqlite_src}>")
  target_compile_definitions(sqlite3 PRIVATE
    SQLITE_THREADSAFE=1
    SQLITE_DEFAULT_MEMSTATUS=0
    SQLITE_OMIT_LOAD_EXTENSION
    SQLITE_OMIT_DEPRECATED
  )
  if(UNIX)
    if(NOT ANDROID)
      target_link_libraries(sqlite3 PRIVATE pthread)
    endif()
    if(NOT APPLE)
      target_link_libraries(sqlite3 PRIVATE dl m)
    else()
      target_link_libraries(sqlite3 PRIVATE m)
    endif()
  endif()
  add_library(SQLite::SQLite3 ALIAS sqlite3)
endfunction()
_pp_third_party_add_sqlite()
