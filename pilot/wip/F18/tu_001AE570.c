typedef struct { int a; char p[0x1C]; int c; int b; } S;
typedef struct { int x0; int n; int m; int p; int q; } U;
typedef struct { char p[0x2C]; char f; } W;
extern unsigned char D_001F21BF;
U *func_00127DB0(int, int, int, int);
int *func_00127C90(int, int);
char *func_00127D30(int, int, int, int);
void func_001ADE90(void *, int, int);
void func_00121230(void *);
void func_001AE570(S *s)
{
    U *u = func_00127DB0(s->a, s->b, 0x6152534C, s->c);
    int *r;
    W *w;
    u->m = (unsigned int)(u->n - 0xC) >> 3;
    {
        int *q = &u->m;
        r = func_00127C90(u->p, u->q);
        w = (W *)(func_00127D30(s->a, s->b, 0x74414354, s->c) - 4);
        if (!(D_001F21BF && (w->f & 2))) {
            if (q[1] == 0x6F336420) func_001ADE90(w, *r, 0);
            else func_001ADE90(w, 0, *r);
        }
    }
    func_00121230(s);
}
