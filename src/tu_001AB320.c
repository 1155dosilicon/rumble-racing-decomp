typedef struct N { struct N *next; } N;
extern N *D_001F31B8;
void func_001AA910(N *, float);
void func_001AB290(void);
void func_001AB320(float t)
{
    N *p;
    for (p = D_001F31B8; p; p = p->next) func_001AA910(p, t);
    func_001AB290();
}
