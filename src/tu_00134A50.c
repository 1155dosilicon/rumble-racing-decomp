typedef struct {
    int n;
    int i;
    int *v;
} S;

void *func_00120E60(int, int, int);
void func_00121230(void *);
int *func_00127C90(int, int);

S *func_00134A50(int a, int b)
{
    int i;
    S *p = (S *)func_00120E60(0xC, 2, 0x40);
    if (p == 0) {
        return 0;
    }
    p->n = b - a + 1;
    p->v = (int *)func_00120E60(p->n * 4, 2, 0x40);
    if (p->v == 0) {
        func_00121230(p);
        return 0;
    }
    for (i = 0; i < p->n; i++) {
        p->v[i] = *func_00127C90(0x6F336420, a + i);
    }
    p->i = 0;
    return p;
}
