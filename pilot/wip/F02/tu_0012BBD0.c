typedef unsigned long long u64;
typedef struct { u64 lo, hi; } Q;
typedef struct { char p0[0x27100]; Q tag[1]; Q body[1023]; Q x2b100; int mode; int *x2b114, *x2b118; int x2b11c, x2b120, x2b124, x2b128, x2b12c, x2b130; float a, b; int first, last; char end[0xc]; } S;
typedef struct { S *x0; int x4; S *x8; int xc, x10, x14; int x18, x1c, x20; unsigned char x24; float x28; } G;
extern G *D_001E9AB4;
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_0012BBD0(void) { G *e = D_001E9AB4; S *s = e->x8; int n;
 switch (e->x24) {
 case 0:
  switch (s->mode) {
  case 0: n = 0x3fd; break;
  case 1: n = F(1022.0f * ((e->x28 - s->a) / (s->b - s->a))); break;
  case 2: n = F(1022.0f * ((s->b - e->x28) / (s->b - s->a))); break;
  case 3: break;
  case 4: { float r; float q; float d; float m; float a; float b; b = s->b; a = s->a; m = (b + a) / 2.0f; d = b - a; q = 1.0f / (0.51f + (e->x28 - m) / d); r = 1.0f / (0.51f + (a - m) / d); n = 0x3fd - F(1021.0f * ((q - r) / (1.0f / (0.51f + (b - m) / d) - r))); } break;
  }
  if (n < 0) n = 0; if (n >= 0x3fe) n = 0x3fd; n++;
  if (s->first == -1 || n < s->first) s->first = n;
  if (s->last == -1 || s->last < n) s->last = n;
  s->x2b11c = (int)&s->tag[n]; s->x2b120 = 0; s->x2b114 = &s->x2b11c; s->x2b118 = &s->x2b120; break;
 case 1: s->x2b114 = &s->x2b124; s->x2b118 = &s->x2b128; break;
 case 2: s->x2b114 = &s->x2b12c; s->x2b118 = &s->x2b130; break;
 } }
