typedef struct N { struct N *next; } N;
extern N *D_001F31B4;
void func_001A8B70(N *);
void func_001A9E00(void)
{
    N *p = D_001F31B4;
    while (p) {
        N *n = p->next;
        func_001A8B70(p);
        p = n;
    }
    D_001F31B4 = 0;
}
