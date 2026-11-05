typedef struct N { struct N *next; } N;
extern N *D_001F31B4;
void func_001A8BD0(N *, float);
void func_001A9CC0(void);
void func_001A9D50(float t)
{
    N *p;
    for (p = D_001F31B4; p; p = p->next) func_001A8BD0(p, t);
    func_001A9CC0();
}
