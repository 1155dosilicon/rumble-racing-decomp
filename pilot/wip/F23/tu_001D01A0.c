#pragma cplusplus on
extern "C" {
extern int D_001EDB40[64]; extern char D_001EDBEC[0x100], D_001EDBF0[0x100], D_001EDBF4[0x100]; extern void func_001D67A0(char *, int, int, float, float, float);
static char func_001D01A0(char *p) { return p[0xC46]; }
void func_001D1C60(char *p) {
  int k; unsigned char u;
  if (D_001EDB40[(unsigned char)p[0xC47]] & 0x20) {
    if ((unsigned char)func_001D01A0(p) < 3) {
      k = (unsigned char)p[0xC46] << 8;
      u = p[0xC88];
      func_001D67A0(p + 0xC94, 6, u ? 1 : 0, *(float *)(D_001EDBEC + k), *(float *)(D_001EDBF0 + k), *(float *)(D_001EDBF4 + k));
    }
  }
}
}
