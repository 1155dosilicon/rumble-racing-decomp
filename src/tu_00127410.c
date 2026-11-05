typedef struct { int x0, x4, x8, xc, x10; } S;
extern S *D_001F0180;
void func_00127410(int i, int k, int v)
{
    S *p = D_001F0180;
    switch (k) {
    case 0x7E:
        p[i].x0 = v;
        break;
    }
}
