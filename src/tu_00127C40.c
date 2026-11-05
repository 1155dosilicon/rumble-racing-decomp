typedef struct T { int x0, x4, x8; struct T *xc; } T;
extern T *D_001F0190, *D_001F018C;
void func_00127BA0(T *);
void func_00127C40(void)
{
    T *p = D_001F0190;
    T *n;
    while (p != 0) {
        n = p;
        p = p->xc;
        func_00127BA0(n);
    }
    D_001F0190 = 0;
    D_001F018C = 0;
}
