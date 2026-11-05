#pragma cplusplus on
extern "C" {
extern char D_001EDBF8[0x100], D_001EDBFC[0x100], D_001EDC00[0x100]; extern void func_001D6F30(char *, float *, float, float, float);
void func_001D0C80(char *p, float x, float y) {
  float t[4]; float v = *(float *)(p + 0xC7C); int k = (unsigned char)p[0xC46] << 8; float s = *(float *)(D_001EDC00 + k); float o = 0.017f * s; float xx = o + *(float *)(D_001EDBF8 + k) + x; float yy = o + *(float *)(D_001EDBFC + k) + y;
  t[0] = v; t[1] = v; t[2] = 0.0f; t[3] = 0.5f;
  func_001D6F30(p + 0x90, t, xx, yy, 1.3f * s);
}
}
