extern int D_001EEF98;
extern int D_001EEF9C;
extern int *D_001EEFA0;
int func_00120CE0(int n)
{
    int i;
    int *q;
    for (i = D_001EEF98 - 2, q = &D_001EEFA0[i]; i > 0; i -= 2, q -= 2) {
        if (q[1] - q[0] >= n) return i;
    }
    i = D_001EEF9C - 2;
    q = &D_001EEFA0[i];
    goto check;
    do {
        if (q[1] - q[0] >= n) return i;
        q -= 2;
        i -= 2;
check:  ;
    } while (i >= D_001EEF98);

    return -1;
}
