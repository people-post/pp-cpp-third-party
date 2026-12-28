#include <opus.h>

#include <stdio.h>

int main(void) {
  int error = OPUS_OK;
  OpusEncoder* enc = opus_encoder_create(48000, 1, OPUS_APPLICATION_VOIP, &error);
  if (error != OPUS_OK) {
    return 1;
  }
  opus_int16 pcm[960] = {0};
  unsigned char packet[400];
  const opus_int32 bytes = opus_encode(enc, pcm, 960, packet, (opus_int32)sizeof(packet));
  opus_encoder_destroy(enc);
  if (bytes <= 0) {
    return 1;
  }
  printf("%s alone: ok\n", opus_get_version_string());
  return 0;
}
