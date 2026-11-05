extern int func_001B5F40(int, int, void *, void *, void *, float);
extern void func_0012C1B0(int); extern void func_0012C270(int, float); extern void func_001CDED0(char *, int); extern void func_0012C290(char *, int); extern void func_001CE570(void);
inline int w(char *a, int b, int c) { return func_001B5F40(b, c, a + 0x2590, a + 0x25A8, a + 0x25A4, *(float *)(a + 0x25A0)); }
void func_001CED60(char *a, int b, int c) {
  if (*(int *)(a + 0x2580)) {
    if (w(a, b, c)) {
      func_0012C1B0(1); func_0012C270(2, 0.0f); func_001CDED0(a, b);
      func_0012C290(a + *(int *)(a + 0x2584) * 0x12C0, *(int *)(a + 0x2580));
      func_001CE570();
    }
  }
}
