typedef struct { int a, b; } E; typedef struct { char p[0x1FB0]; E e[12][24]; char q[0x31B0 - 0x1FB0 - 12 * 24 * 8]; float t[60]; } D;
extern float *D_001F2044; extern D *D_001EDB28;
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001CEF50(void) {
  int i, j, k;
  for (i = 0; i < 60; i++) D_001EDB28->t[i] = 0.01f * D_001F2044[F(2607.5945f * (6.2831855f * i / 60.0f)) & 0x3FFF];
  for (j = 0; j < 12; j++) for (k = 0; k < 24; k++) { E *e = &D_001EDB28->e[j][k]; e->a = 0; e->b = 0; }
}
