typedef unsigned long long u64;
typedef struct { u64 lo, hi; } Q;
typedef struct { char p0[0x27100]; Q tag[1024]; Q x2b100; int mode; int *x2b114, *x2b118; int x2b11c, x2b120, x2b124, x2b128, x2b12c, x2b130; float a, b; int first, last; int x144; } S;
void func_0012C470(S *s) { int b; Q *q; int a;
 s->x144 = (int)s; a = s->first; if (a == -1) { a = 0; b = -1; } else { b = s->last; if (b != 0x3fe) b++; }
 *(__int128 *)&s->tag[0] = 0; s->tag[0].lo = (u64)(unsigned)&s->tag[1] << 32 | 0x20000000;
 q = &s->tag[a]; for (; a <= b; a++) { *(__int128 *)q = 0; q->lo = (u64)(unsigned)(q + 1) << 32 | 0x20000000; q++; }
 *(__int128 *)&s->tag[1023] = 0; s->tag[1023].lo = (u64)(unsigned)&s->x2b100 << 32 | 0x20000000;
 s->first = -1; s->last = -1; s->x2b124 = (int)s->tag; s->x2b128 = 0; s->x2b12c = (int)&s->tag[1023]; s->x2b130 = 0; }
