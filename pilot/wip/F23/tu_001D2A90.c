inline int F(float f) { int r; asm { cvt.w.s f, f; mfc1 r, f; } return r; }
typedef struct { float x0, x4, x8, xC, x10, x14, x18; char p[0xBC - 0x1C]; float xBC; char q[0x40]; } U; extern U D_001EDB60[4];
extern void func_001D2A50(char *, int, float, float, float, float);
void func_001D2A90(char *p, int a) {
  char *e = p + a * 8; int i = a; U *t; int n; 
  while (i < *(int *)(p + 0xC3C) - 1) {
    t = &D_001EDB60[(unsigned char)p[0xC46]]; n = F(t->x10);
    { float a = (i + 1) / n, b = i / n, c = (i + 1) % n, d = i % n;
    func_001D2A50(p, *(int *)(e + 0xBBC), t->x0 + t->xBC * (c * t->x8 + a * t->x14), t->x4 + t->xBC * (c * t->xC + a * t->x18), t->x0 + t->xBC * (d * t->x8 + b * t->x14), t->x4 + t->xBC * (d * t->xC + b * t->x18)); }
    *(float *)(e + 0xBB0) = *(float *)(e + 0xBB8); *(float *)(e + 0xBB4) = *(float *)(e + 0xBBC);
    i++; e += 8;
  }
  *(int *)(p + 0xC3C) -= 1;
}
