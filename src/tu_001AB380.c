typedef struct N { struct N *next; } N;
extern N *D_001F31B8;
void func_001AB220(N *);
void func_001AB380(void)
{
    N *p;
    for (p = D_001F31B8; p; p = p->next) func_001AB220(p);
}
