#pragma cplusplus on
extern "C" {
extern char D_001EDC40[0x100], D_001EDC44[0x100], D_001EDC48[0x100]; extern void func_001D7630(char *); extern void func_001D67A0(char *, int, int, float, float, float);
void func_001D0AE0(char *p, char *b) {
  char *q = p + 0xB80; int c;
  func_001D7630(q + 0x10);
  c = (unsigned char)p[0xC46] << 8;
  func_001D67A0(b, 8, 5, *(float *)(D_001EDC40 + c), *(float *)(D_001EDC44 + c), *(float *)(q + 4) * *(float *)(D_001EDC48 + c));
}
}
