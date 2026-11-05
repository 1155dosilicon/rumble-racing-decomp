typedef struct { unsigned short k; unsigned char v; char p; int q; int off; int n1; int n2; } I;
typedef struct S { I *d; char p[0x18]; int tag; int e; int n; } S;
extern int D_001F31BC;
extern volatile unsigned char D_001F3641;
int func_001B6290(int, S *, int, int);
int func_001ACBD0(void);
S *func_001ABAE0(char *, int, int, int, int);
void func_00121230(void *);
void func_001ABB80(S *s)
{
    int r = 1;
    if (D_001F31BC) {
        I *d = s->d;
        int n = s->n + ((char *)d - (char *)s);
        int m = n & 0x3F;
        if (m) n += 0x40 - m;
        switch (s->tag) {
        case 0x43766B68:
            r = func_001B6290(0, s, n, 0);
            break;
        case 0x43766B62:
            r = func_001B6290(1, s, n, 0);
            break;
        case 0x43736864:
            if (d->k == 7) r = func_001B6290(2, s, n, 0);
            break;
        case 0x43656E67:
            if (d->k == 2 && d->v == 1) {
                char *q;
                char id;
                int a, b;
                S *x, *y;
                while (D_001F3641 == 1) {}
                q = (char *)d + d->off;
                id = func_001ACBD0();
                a = d->n1;
                b = d->n2;
                x = func_001ABAE0(q, a, 0x43766B68, id, 1);
                if (x) {
                    q += a;
                    y = func_001ABAE0(q, b, 0x43766B62, id, 1);
                    if (y) {
                        func_001ABB80(x);
                        func_001ABB80(y);
                    } else {
                        func_00121230(x);
                    }
                }
            }
            break;
        }
    }
    if (r) func_00121230(s);
}
