extern int D_001EDB40[64]; extern char D_001EDC04[0x100], D_001EDC08[0x100], D_001EDC0C[0x100], D_001EDC10[0x100]; extern char func_001D01A0(char *); extern void func_001CAB30(int, float, float, float, float); extern void func_001CAA30(int);
void func_001D1880(char *p) {
  int k;
  if ((unsigned char)func_001D01A0(p) >= 3) { if (!(D_001EDB40[(unsigned char)p[0xC47]] & 0x1000)) return; }
  else { if (!(D_001EDB40[(unsigned char)p[0xC47]] & 0x40)) return; }
  k = (unsigned char)p[0xC46] << 8;
  func_001CAB30(*(int *)(p + 0xC90), *(float *)(D_001EDC04 + k), *(float *)(D_001EDC08 + k), *(float *)(D_001EDC0C + k), *(float *)(D_001EDC10 + k));
  func_001CAA30(*(int *)(p + 0xC90));
}
