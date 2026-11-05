extern int D_001EEF98;
extern int D_001EEF9C;
extern int *D_001EEFA0;
int func_00120C40(int n)
{
    int i;
    int *q;
    q = &D_001EEFA0[D_001EEF98];
    i = D_001EEF98;
    goto check;
    do {
        if (q[1] - q[0] >= n) return i;
        q += 2;
        i += 2;
check:  ;
    } while (i < D_001EEF9C);
    q = &D_001EEFA0[1];
    i = 1;
    goto check2;
    do {
        if (q[1] - q[0] >= n) return i;
        q += 2;
        i += 2;
check2:  ;
    } while (i < D_001EEF98);
    return -1;
}
