#include <sqlite3.h>

#include <stdio.h>

int main(void) {
  printf("sqlite %s alone: ok\n", sqlite3_libversion());
  return 0;
}
