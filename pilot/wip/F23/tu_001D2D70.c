inline int F(float f) { int r; asm { cvt.w.s f, f; mfc1 r, f; } return r; }
typedef struct { char p[0x80]; float a, b, c, d; char q[0x20]; } Q; extern Q D_001EE520[3]; extern void func_001D2910(int, Q *, int);
extern char D_001EDB60[0x100], D_001EDB64[0x100], D_001EDB68[0x100], D_001EDB6C[0x100], D_001EDB70[0x100], D_001EDB74[0x100], D_001EDB78[0x100], D_001EDC1C[0x100];
void func_001D2D70(char *p, int a, int i) {
  float q, b, r, m, g, c, o; int n; int k = (unsigned char)p[0xC46] << 8; m = *(float *)(D_001EDC1C + k); g = *(float *)(D_001EDB70 + k); b = *(float *)(D_001EDB68 + k); n = F(g); c = *(float *)(D_001EDB74 + k); o = *(float *)(D_001EDB60 + k); q = i / n; r = i % n;
  D_001EE520[0].a = D_001EE520[0].c = D_001EE520[1].a = D_001EE520[1].c = D_001EE520[2].a = D_001EE520[2].c = o + m * (r * b + q * c);
  D_001EE520[0].b = D_001EE520[0].d = D_001EE520[1].b = D_001EE520[1].d = D_001EE520[2].b = D_001EE520[2].d = *(float *)(D_001EDB64 + k) + m * (r * *(float *)(D_001EDB6C + k) + q * *(float *)(D_001EDB78 + k));
  func_001D2910(a, D_001EE520, 3);
}
