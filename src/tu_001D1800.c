extern int D_001EDB40[64]; extern void func_001D1260(char *, float, float, float); extern void func_001D0C80(char *, float, float); extern void func_001D0B90(char *, float, float); extern void func_001D0D20(char *, float, float);
void func_001D1800(char *p, float f) {
  if (D_001EDB40[(unsigned char)p[0xC47]] & 2) { func_001D1260(p, 0.0f, 0.0f, f); func_001D0C80(p, 0.0f, 0.0f); func_001D0B90(p, 0.0f, 0.0f); func_001D0D20(p, 0.0f, 0.0f); }
}
