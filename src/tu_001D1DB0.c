extern int D_001EDB40[64]; extern char func_001D01A0(char *); extern void func_001D1950(char *, int); extern void func_001D19F0(char *, int); extern void func_001D19A0(char *, int); extern void func_001D67A0(char *, int, int, float, float, float);
extern char D_001EDBD4[0x100], D_001EDBD8[0x100], D_001EDBDC[0x100], D_001EDBE0[0x100], D_001EDBE4[0x100], D_001EDBE8[0x100], D_001EDC2C[0x100], D_001EDC30[0x100], D_001EDC34[0x100], D_001EDC20[0x100], D_001EDC24[0x100], D_001EDC28[0x100], D_001E95FC[];
inline int mode(char *p, int x) { if (x == 1) return 2; if (x == *(int *)(p + 0xC74)) return 4; return 0; }
void func_001D1DB0(char *p) {
  char c[0x88]; char a[4]; char b[4]; int k;
  if (!(D_001EDB40[(unsigned char)p[0xC47]] & 4)) return;
  if (*(int *)(p + 0xC74) == 1) return;
  if ((unsigned char)func_001D01A0(p) >= 3) return;
  func_001D1950(a, *(int *)(p + 0xC6C));
  func_001D19F0(b, *(int *)(p + 0xC74));
  { int m = mode(p, *(int *)(p + 0xC6C)); k = (unsigned char)p[0xC46] << 8; func_001D67A0(a, 4, m, *(float *)(D_001EDBD4 + k), *(float *)(D_001EDBD8 + k), *(float *)(D_001EDBDC + k)); }
  k = (unsigned char)p[0xC46] << 8; func_001D67A0(b, 5, 0, *(float *)(D_001EDBE0 + k), *(float *)(D_001EDBE4 + k), *(float *)(D_001EDBE8 + k));
  if (*(int *)(p + 0xC70)) {
    func_001D19A0(c, *(int *)(p + 0xC70));
    k = (unsigned char)p[0xC46] << 8; func_001D67A0(D_001E95FC, 7, 0, *(float *)(D_001EDC2C + k), *(float *)(D_001EDC30 + k), *(float *)(D_001EDC34 + k));
    { int m = mode(p, *(int *)(p + 0xC70)); k = (unsigned char)p[0xC46] << 8; func_001D67A0(c, 7, m, *(float *)(D_001EDC20 + k), *(float *)(D_001EDC24 + k), *(float *)(D_001EDC28 + k)); }
  }
}
