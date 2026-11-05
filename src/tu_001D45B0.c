extern void func_001D6E90(char *, int, int); extern void func_001D67A0(char *, int, int, float, float, float);
void func_001D45B0(char *p) {
  int n = *(int *)(p + 0x628); float x, y; char b[4];
  if (n > 1) {
  x = *(float *)(p + 0x630) + 1.4f * *(float *)(p + 0x62C) * *(float *)(p + 0x63C);
  y = *(float *)(p + 0x634) + -0.8f * *(float *)(p + 0x62C) * *(float *)(p + 0x63C);
  n = (n < 0) ? 0 : (n > 99 ? 99 : n);
  func_001D6E90(b, n, 0); b[2] = 0;
  func_001D67A0(b, 1, 0, x, y, 0.65f * *(float *)(p + 0x63C));
  }
}
