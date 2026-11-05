extern int D_001EEF98;
extern int D_001EEF9C;
extern int *D_001EEFA0;
int func_00120D80(int n)
{
    int i, *q, sz;
    int bestsz = 0x40000000;
    int best = -1;
    for (i = D_001EEF98 - 2, q = &D_001EEFA0[i]; i > 0; i -= 2, q -= 2) {
        sz = q[1] - q[0];
        if (sz == n) return i;
        if (sz >= n && sz <= bestsz) {
            bestsz = sz;
            best = i;
        }
    }
    i = D_001EEF9C - 2;
    q = &D_001EEFA0[i];
    goto check;
    do {
        sz = q[1] - q[0];
        if (sz == n) return i;
        if (sz >= n && sz <= bestsz) {
            bestsz = sz;
            best = i;
        }
        q -= 2;
        i -= 2;
check:  ;
    } while (i >= D_001EEF98);
    return best;
}
