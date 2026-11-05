extern void func_001D0250(char *, float); extern void func_001D7310(void); extern void func_001D0620(char *, float); extern void func_001D11E0(char *); extern void func_001D1880(char *); extern void func_001D1800(char *, float); extern void func_001D6250(char *, float); extern void func_001D3BC0(char *, float); extern void func_001D1F90(char *); extern void func_001D1BC0(char *); extern void func_001D1DB0(char *); extern void func_001D1CF0(char *); extern void func_001D1C60(char *);
extern char *D_001EEED0; extern signed char D_001F2145;
static void func_001D3C30(char *p, float f) {}
void func_001D3D60(int i, int t) {
  char *q = D_001EEED0 + i * 0xD20 + 0x640; float f = 0.00083333335f * (float)t;
  func_001D0250(q, f); func_001D7310(); func_001D0620(q, f); func_001D11E0(q); func_001D1880(q); func_001D1800(q, f);
  func_001D6250(q + 0xBF0, D_001F2145 >= 0 ? 0.0f : f);
  func_001D3BC0(q, f); func_001D3C30(q, f); func_001D1F90(q); func_001D1BC0(q); func_001D1DB0(q); func_001D1CF0(q); func_001D1C60(q);
}
