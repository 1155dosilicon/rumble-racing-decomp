extern int D_001F25FC;
extern int *D_001F2600;

int *func_0016D6E0(void)
{
    int i = D_001F25FC;
    int *p = D_001F2600;
    for (; i != 0; i--, p++) {
        *p = 0;
    }
    return D_001F2600;
}
