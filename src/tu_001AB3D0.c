typedef struct N { struct N *next; } N;
extern N *D_001F31B8;
void func_001AA730(N *);
void func_001AB3D0(void)
{
    N *p = D_001F31B8;
    while (p) {
        N *n = p->next;
        func_001AA730(p);
        p = n;
    }
    D_001F31B8 = 0;
}
