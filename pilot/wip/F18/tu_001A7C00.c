typedef unsigned long long u64;
typedef struct { u64 a; u64 b; } Q;
typedef struct { int a; Q *b; int c; Q *d; } S;
typedef struct { int x; S s; } H;
extern H *D_001ECE10;
void func_00108CD8(void);
void func_001A7B60(S *);
static void func_001A7C00(S *p) { p->a = 0; p->c = 0; }
static void func_001A7C10(S *p, unsigned int a, int n)
{
    u64 t = (long long)n | 0x30000000 | (u64)a << 32;
    *(__int128 *)&p->b[p->a] = 0;
    p->b[p->a].a = t;
    p->a++;
}
static void func_001A7C70(S *p)
{
    int n = p->c;
    Q *d = p->d;
    ((u64 *)&d[n])[0] = 0x1000000000008001LL;
    ((u64 *)&d[n])[1] = 0xE;
    ((u64 *)&d[n + 1])[0] = 0;
    ((u64 *)&d[n + 1])[1] = 0x3F;
    func_001A7C10(p, (unsigned int)&p->d[p->c], n + 2 - p->c);
    p->c = n + 2;
}
static void func_001A7CF0(S *p, int a, int w, int b, int c)
{
    int n = p->c;
    Q *d = p->d;
    int w2 = w + 0x3F;
    u64 x0, x1;
    ((u64 *)&d[n])[0] = 0x1000000000008004LL;
    ((u64 *)&d[n])[1] = 0xE;
    w2 /= 64;
    x0 = (long long)w2 << 48;
    x1 = (long long)b << 32;
    x0 = (long long)a << 32 | x0;
    x1 = x1 | (long long)c << 48;
    ((u64 *)&d[n + 1])[0] = x0;
    ((u64 *)&d[n + 1])[1] = 0x50;
    ((u64 *)&d[n + 2])[0] = x1;
    ((u64 *)&d[n + 2])[1] = 0x51;
    ((u64 *)&d[n + 3])[0] = 0x1000000010LL;
    ((u64 *)&d[n + 3])[1] = 0x52;
    ((u64 *)&d[n + 4])[0] = 0;
    ((u64 *)&d[n + 4])[1] = 0x53;
    ((u64 *)&d[n + 5])[0] = 0x0800000000008040LL;
    ((u64 *)&d[n + 5])[1] = 0;
    func_001A7C10(p, (unsigned int)&p->d[p->c], n + 6 - p->c);
    p->c = n + 6;
}
static void func_001A7E30(S *p)
{
    int n = p->c;
    Q *d = p->d;
    ((u64 *)&d[n])[0] = 0x1000000000008001LL;
    ((u64 *)&d[n])[1] = 0xE;
    ((u64 *)&d[n + 1])[0] = 3;
    ((u64 *)&d[n + 1])[1] = 0x53;
    func_001A7C10(p, (unsigned int)&p->d[p->c], n + 2 - p->c);
    p->c = n + 2;
}
inline int C(int x) { int r; asm { plzcw r, x; } return r; }
inline int L(int x)
{
    int n = 30 - C(x);
    if (x == 1 << n) return n;
    return n + 1;
}
void func_001A7F90(S *p, unsigned int src, int b, int w, int h, unsigned char mode)
{
    unsigned int q;
    int cw = w / 16;
    int ch = h / 16;
    int k = L(w);
    int j, i;
    func_001A7C00(p);
    q = src;
    func_001A7C70(p);
    switch (mode) {
    case 1:
        for (i = 0; i < ch; i++) {
            for (j = 0; j < cw; j++) {
                func_001A7CF0(p, b, 1 << k, j * 16, i * 16);
                func_001A7C10(p, q, 0x40);
                q += 0x400;
            }
        }
        break;
    case 0:
        for (j = 0; j < cw; j++) {
            for (i = 0; i < ch; i++) {
                func_001A7CF0(p, b, 1 << k, j * 16, i * 16);
                func_001A7C10(p, q, 0x40);
                q += 0x400;
            }
        }
        break;
    }
    func_001A7E30(p);
}
void func_001A8350(void)
{
    func_00108CD8();
    func_001A7B60(&D_001ECE10->s);
    D_001ECE10->x = 0;
    func_001A7C00(&D_001ECE10->s);
}
