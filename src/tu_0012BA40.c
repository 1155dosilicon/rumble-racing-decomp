typedef unsigned long long u64;
typedef struct { u64 lo, hi; } Q;
typedef struct { char p0[0x27100]; Q tag[1]; Q body[1023]; Q x2b100; int mode; int *x2b114, *x2b118; int x2b11c, x2b120, x2b124, x2b128, x2b12c, x2b130; float a, b; int first, last; char end[0xc]; } S;
typedef struct { S *x0; int x4; S *x8; int xc, x10, x14; int x18, x1c, x20; unsigned char x24; float x28; } G;
extern G *D_001E9AB4;
static void func_0012BA40(S *s) {
 if (s->first == -1) { *(__int128 *)&s->body[0] = 0; s->body[0].lo = (u64)(unsigned)&s->body[1022] << 32 | 0x20000000; return; }
 if (s->first != 1) { *(__int128 *)&s->body[0] = 0; s->body[0].lo = (u64)(unsigned)&s->tag[s->first] << 32 | 0x20000000; }
 { int last = s->last; if (last + 1 != 0x3ff) { Q *t = (Q *)((char *)s + 0x27110); *(__int128 *)&t[last] = 0; s->body[s->last].lo = (u64)(unsigned)&s->body[1022] << 32 | 0x20000000; } }
}
void func_0012BB70(void) { int i; S *s = &D_001E9AB4->x0[D_001E9AB4->x14 * 4]; for (i = 0; i < 4; i++) func_0012BA40(s++); }
