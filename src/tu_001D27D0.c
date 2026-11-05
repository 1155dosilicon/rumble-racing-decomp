extern char D_001EDC14[0x100], D_001EDC18[0x100], D_001EDC1C[0x100]; extern void func_001D2800(char *, int); extern void func_001D6220(char *, float, float, float); extern void func_001D61C0(char *); extern void func_001D2600(char *); extern void func_001D25D0(char *);
static void func_001D27D0(char *p) { *(int *)(p + 0xC40) = 0; }
static void func_001D27E0(char *p) { *(int *)(p + 0xC3C) = 0; }
static void func_001D27F0(char *p) { p[0xC44] = 0; p[0xC45] = 0; }
void func_001D2810(char *p, int x) {
  int k;
  func_001D2800(p, x);
  k = (unsigned char)p[0xC46] << 8;
  func_001D6220(p + 0xBF0, *(float *)(D_001EDC14 + k), *(float *)(D_001EDC18 + k), *(float *)(D_001EDC1C + k));
  func_001D61C0(p + 0xBF0);
  func_001D27F0(p); func_001D27E0(p); func_001D27D0(p);
  func_001D2600(p); func_001D25D0(p);
}
