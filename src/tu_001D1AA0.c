extern char D_001E95F0[]; extern void func_0011AF44(char *, char *); extern void func_001D6E90(char *, int, int);
void func_001D1AA0(char *a, int t) {
  int h, m;
  t %= 0x41EB00;
  h = t / 72000; t -= h * 72000;
  m = t / 1200; t -= m * 1200;
  func_0011AF44(a, D_001E95F0);
  func_001D6E90(a, h, 1); func_001D6E90(a + 3, m, 1); func_001D6E90(a + 6, t * 100 / 1200, 1);
}
