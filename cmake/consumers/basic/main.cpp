#include <sqlite3.h>
#include <zlib.h>

#include <cstdio>

int main() {
  std::printf("zlib %s, sqlite %s\n", zlibVersion(), sqlite3_libversion());
  return 0;
}
