// Each library links and works under its standard name: ZLIB::ZLIB, SQLite::SQLite3, GTest::gtest.

#include <gtest/gtest.h>
#include <sqlite3.h>
#include <zlib.h>

#include <string>
#include <vector>

TEST(Zlib, IsTheVersionInUpstreamJson) {
  EXPECT_STREQ(zlibVersion(), "1.3");
}

TEST(Zlib, CompressRoundTrip) {
  const std::string text(4096, 'p');
  uLongf packed_size = compressBound(static_cast<uLong>(text.size()));
  std::vector<Bytef> packed(packed_size);
  ASSERT_EQ(compress(packed.data(), &packed_size, reinterpret_cast<const Bytef*>(text.data()),
                     static_cast<uLong>(text.size())),
            Z_OK);
  EXPECT_LT(packed_size, text.size());
  std::string back(text.size(), '\0');
  uLongf back_size = static_cast<uLongf>(back.size());
  ASSERT_EQ(uncompress(reinterpret_cast<Bytef*>(back.data()), &back_size, packed.data(), packed_size), Z_OK);
  EXPECT_EQ(back, text);
}

TEST(Sqlite, IsTheVersionInUpstreamJson) {
  EXPECT_STREQ(sqlite3_libversion(), "3.53.3");
}

TEST(Sqlite, BuiltWithTheAppsOptions) {
  EXPECT_EQ(sqlite3_threadsafe(), 1);
  EXPECT_EQ(sqlite3_compileoption_used("OMIT_LOAD_EXTENSION"), 1);
  EXPECT_EQ(sqlite3_compileoption_used("OMIT_DEPRECATED"), 1);
  EXPECT_EQ(sqlite3_compileoption_used("DEFAULT_MEMSTATUS=0"), 1);
}

TEST(Sqlite, InMemoryDatabase) {
  sqlite3* db = nullptr;
  ASSERT_EQ(sqlite3_open(":memory:", &db), SQLITE_OK);
  ASSERT_EQ(sqlite3_exec(db, "CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (7);", nullptr, nullptr, nullptr),
            SQLITE_OK);
  sqlite3_stmt* stmt = nullptr;
  ASSERT_EQ(sqlite3_prepare_v2(db, "SELECT v FROM t", -1, &stmt, nullptr), SQLITE_OK);
  ASSERT_EQ(sqlite3_step(stmt), SQLITE_ROW);
  EXPECT_EQ(sqlite3_column_int(stmt, 0), 7);
  sqlite3_finalize(stmt);
  sqlite3_close(db);
}
