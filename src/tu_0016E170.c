extern unsigned int D_001F25FC;
extern void **D_001F2600;

void *func_0016E170(int a0, int a1)
{
    a0 += a1;
    if (a0 < 0) {
        a0 += D_001F25FC;
    } else if ((unsigned int)a0 >= D_001F25FC) {
        a0 -= D_001F25FC;
    }
    return D_001F2600[a0];
}
