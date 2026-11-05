typedef struct N { struct N *next; } N;
extern N *D_001F31B4;
void func_001A9690(N *);
void func_001A9DB0(void)
{
    N *p;
    for (p = D_001F31B4; p; p = p->next) func_001A9690(p);
}
