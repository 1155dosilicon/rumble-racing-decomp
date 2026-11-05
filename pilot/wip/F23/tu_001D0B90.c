#pragma cplusplus on
extern "C" {
extern char D_001EDBF8[0x100], D_001EDBFC[0x100], D_001EDC00[0x100];
struct C { float r, g, b, a; C() { g = 0.0f; b = 0.0f; a = 0.4f; } void set(float R, float G, float B, float A) { r = R; g = G; b = B; a = A; } };
extern void func_001D6F30(char *, C *, float, float, float);
void func_001D0B90(char *p, float x, float y) {
  C t; int k = (unsigned char)p[0xC46] << 8;
  t.set(0.45f, 0.45f, 0.45f, 0.5f);
  func_001D6F30(p, &t, *(float *)(D_001EDBF8 + k) + x, *(float *)(D_001EDBFC + k) + y, *(float *)(D_001EDC00 + k));
}
}
