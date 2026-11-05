typedef struct { char p[0x48]; char *x48; char q[4]; } E; extern E *D_001EEED0; extern int func_001D6510(char *, E *); extern int func_001D2970(char *, int); extern void func_001D24A0(char *, int, int, float); extern void func_001D3030(char *, int, int); extern void func_001D2550(char *, int, int, float); extern void func_001D3140(char *, int, int);
static int func_001D29F0(char *p, int x, int c) { int i = *(int *)(p + 0xc40); char *e; *(int *)(p + 0xc40) = i + 1; e = p + i * 12; *(int *)(e + 0xbc4) = x; e[0xbc0] = c; e[0xbc1] = 0; return i; }
void func_001D36F0(char *p, int c, float f) {
  E *q = &D_001EEED0[(unsigned char)c]; int r, s, n;
  q->x48 = p + 0xC89;
  r = func_001D6510(p + 0xC14, q);
  s = func_001D2970(p, c);
  if (s == -1) { n = func_001D29F0(p, r, c); func_001D24A0(p, n, 2, f); func_001D3030(p, r, n); }
  else { func_001D2550(p, s, c, f); func_001D3140(p, r, s); }
}
