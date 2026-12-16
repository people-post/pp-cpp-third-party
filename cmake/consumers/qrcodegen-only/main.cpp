#include <qrcodegen.hpp>

#include <cstdio>

int main() {
  const qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText("qrcodegen alone", qrcodegen::QrCode::Ecc::MEDIUM);
  std::printf("qrcodegen alone: version %d, %d modules: ok\n", qr.getVersion(), qr.getSize());
  return qr.getSize() == qr.getVersion() * 4 + 17 ? 0 : 1;
}
