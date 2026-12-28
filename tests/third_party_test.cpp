// Each library links and works under its standard name: ZLIB::ZLIB, SQLite::SQLite3, qrcodegen, Opus::opus,
// GTest::gtest.

#include <gtest/gtest.h>
#include <opus.h>
#include <qrcodegen.hpp>
#include <sqlite3.h>
#include <zlib.h>

#include <cmath>
#include <cstdint>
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

namespace {
/** QrCode::encodeText("Hello, world!", Ecc::LOW) from qrcodegen 1.8.0: '#' dark, '.' light, row by row. */
const std::string kHelloWorldRows =
    "#######.....#.#######\n"
    "#.....#..#.#..#.....#\n"
    "#.###.#.#.###.#.###.#\n"
    "#.###.#.#.....#.###.#\n"
    "#.###.#.##..#.#.###.#\n"
    "#.....#.####..#.....#\n"
    "#######.#.#.#.#######\n"
    "........#.#..........\n"
    "#.#####..###..#####..\n"
    "...##..##...##..###.#\n"
    "...#..#.###.###..###.\n"
    ".##..#.#..####.#.##..\n"
    "##.####.#...#.##....#\n"
    "........#....#####...\n"
    "#######..##.####..##.\n"
    "#.....#.#.#.##.#.###.\n"
    "#.###.#.##.####.#..##\n"
    "#.###.#.#.#....###...\n"
    "#.###.#.#####.##..#..\n"
    "#.....#...#.##..###..\n"
    "#######.##.#..#.#..#.\n";
} // namespace

// The smallest code for a short text, and a module pattern pinned from qrcodegen 1.8.0 (UPSTREAM.json): a different
// version or a broken build changes the rows.
TEST(Qrcodegen, EncodesAsVersionOneEightZero) {
  using qrcodegen::QrCode;
  const QrCode qr = QrCode::encodeText("Hello, world!", QrCode::Ecc::LOW);
  EXPECT_EQ(qr.getVersion(), 1);
  EXPECT_EQ(qr.getSize(), 21);
  std::string rows;
  for (int y = 0; y < qr.getSize(); ++y) {
    for (int x = 0; x < qr.getSize(); ++x) {
      rows += qr.getModule(x, y) ? '#' : '.';
    }
    rows += '\n';
  }
  EXPECT_EQ(rows, kHelloWorldRows);
}

TEST(Qrcodegen, FitsAClaimCodeSizedText) {
  using qrcodegen::QrCode;
  const QrCode qr = QrCode::encodeText(std::string(600, 'A').c_str(), QrCode::Ecc::MEDIUM);
  EXPECT_GT(qr.getVersion(), 10);
  EXPECT_EQ(qr.getSize(), qr.getVersion() * 4 + 17);
}

TEST(Opus, IsTheVersionInUpstreamJson) {
  EXPECT_STREQ(opus_get_version_string(), "libopus 1.5.2");
}

// Speech over a network: a VoIP encoder with its rate, complexity and in-band FEC set, 20 ms frames of a tone at
// 48 kHz, each packet's length read back, decoded, and one lost packet filled in by the decoder.
TEST(Opus, VoipFramesRoundTrip) {
  constexpr int kRate = 48000;
  constexpr int kFrame = kRate / 50; // 20 ms
  int error = OPUS_OK;
  OpusEncoder* enc = opus_encoder_create(kRate, 1, OPUS_APPLICATION_VOIP, &error);
  ASSERT_EQ(error, OPUS_OK);
  ASSERT_NE(enc, nullptr);
  EXPECT_EQ(opus_encoder_ctl(enc, OPUS_SET_BITRATE(24000)), OPUS_OK);
  EXPECT_EQ(opus_encoder_ctl(enc, OPUS_SET_COMPLEXITY(5)), OPUS_OK);
  EXPECT_EQ(opus_encoder_ctl(enc, OPUS_SET_INBAND_FEC(1)), OPUS_OK);
  EXPECT_EQ(opus_encoder_ctl(enc, OPUS_SET_PACKET_LOSS_PERC(10)), OPUS_OK);
  opus_int32 lookahead = 0;
  EXPECT_EQ(opus_encoder_ctl(enc, OPUS_GET_LOOKAHEAD(&lookahead)), OPUS_OK);
  EXPECT_GT(lookahead, 0);
  OpusDecoder* dec = opus_decoder_create(kRate, 1, &error);
  ASSERT_EQ(error, OPUS_OK);
  ASSERT_NE(dec, nullptr);

  std::vector<opus_int16> pcm(kFrame);
  std::vector<opus_int16> out(kFrame);
  std::vector<unsigned char> packet(1500);
  double last_energy = 0;
  for (int f = 0; f < 25; ++f) {
    for (int i = 0; i < kFrame; ++i) {
      const double t = static_cast<double>(f * kFrame + i) / kRate;
      pcm[i] = static_cast<opus_int16>(8000.0 * std::sin(2.0 * 3.14159265358979 * 440.0 * t));
    }
    const opus_int32 bytes =
        opus_encode(enc, pcm.data(), kFrame, packet.data(), static_cast<opus_int32>(packet.size()));
    ASSERT_GT(bytes, 0) << "frame " << f;
    EXPECT_EQ(opus_packet_get_nb_samples(packet.data(), bytes, kRate), kFrame);
    ASSERT_EQ(opus_decode(dec, packet.data(), bytes, out.data(), kFrame, 0), kFrame);
    last_energy = 0;
    for (const opus_int16 s : out) {
      last_energy += static_cast<double>(s) * s;
    }
  }
  // The tone comes back: its mean square is 8000²/2 = 32e6; well past a quarter of it once the codec has settled.
  EXPECT_GT(last_energy / kFrame, 8e6);
  // A lost packet: the decoder fills in a frame of its own.
  EXPECT_EQ(opus_decode(dec, nullptr, 0, out.data(), kFrame, 0), kFrame);

  opus_decoder_destroy(dec);
  opus_encoder_destroy(enc);
}
