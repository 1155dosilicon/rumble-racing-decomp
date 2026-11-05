extern int D_001EDB40[64]; extern char D_001EDBC8[0x100], D_001EDBCC[0x100], D_001EDBD0[0x100]; extern char func_001D01A0(char *); extern void func_001D1A40(char *, int, int); extern void func_001D67A0(char *, int, int, float, float, float);
void func_001D1BC0(char *p) {
  char b[8]; int k;
  if (D_001EDB40[(unsigned char)p[0xC47]] & 0x10) {
    if ((unsigned char)func_001D01A0(p) < 3) {
      func_001D1A40(b, *(int *)(p + 0xC64), *(int *)(p + 0xC68));
      k = (unsigned char)p[0xC46] << 8;
      func_001D67A0(b, 3, 0, *(float *)(D_001EDBC8 + k), *(float *)(D_001EDBCC + k), *(float *)(D_001EDBD0 + k));
    }
  }
}
