typedef struct { float p[0x20]; float a, b, c, d; float e; float f; float g; char q[0xB0 - 0x9C]; } Q;
typedef struct { char p[0xFC]; float x; int y; } U;
extern char D_001EDBFC[0x100], D_001EDC00[0x100], D_001EDBF8[0x100], D_001EDC14[0x100], D_001EDC18[0x100], D_001E4610[]; extern U D_001EDB60[4];
typedef struct { int a[0x12]; char *b; int c; } Z;
extern void func_001D62F0(void *, int, int); extern int func_001D6510(char *, Z *); extern void func_00120330(void *, void *, int); extern void func_001D0C30(char *, int);
void func_001D2600(char *p) {
  Z t; Q *s; int k, i; float x, y, m;
  func_001D62F0(p, 0x580, 0x300); func_001D62F0(p + 0x48, 0x580, 0x300); func_001D62F0(p + 0x90, 0x70, 0x3F0); func_001D62F0(p + 0xB34, 0x580, 0x3C0);
  func_001D62F0(&t, 0x550, 0x3C0);
  t.b = p + 0xC8A; t.c = 1;
  *(int *)(p + 0xD8) = func_001D6510(p + 0xC14, &t);
  s = (Q *)(p + 0xE0);
  func_00120330(s, D_001E4610, 0xA50);
  k = (unsigned char)p[0xC46] << 8;
  x = *(float *)(D_001EDBF8 + k); m = *(float *)(D_001EDC00 + k); y = *(float *)(D_001EDBFC + k);
  x += 0.073f * m - *(float *)(D_001EDC14 + k);
  y -= *(float *)(D_001EDC18 + k);
  m = m * 0.024f;
  for (i = 0; i < 15; i++) {
    s->a = x + s->a * m; s->b = y + s->b * m; s->c = x + s->c * m; s->d = y + s->d * m;
    s->f = s->f * m * D_001EDB60[(unsigned char)p[0xC46]].x; s->g = s->g * m * D_001EDB60[(unsigned char)p[0xC46]].x;
    s++;
  }
  p[0xB31] = 0; *(int *)(p + 0xB7C) = 0;
  func_001D0C30(p, 0);
}
