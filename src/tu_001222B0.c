typedef struct { int x0; char p[0x20]; } S;
extern S D_001EEFB0[4];
extern int D_001EEFA4, D_001E9760, D_001EF040;
extern int D_001E9764[16];
int func_001107D8(int, int, void *, int *);
int func_001119B8(void);
int func_001222B0(int slot, void *buf, unsigned size, unsigned off)
{
    int lsn, i, n;
    if (D_001EEFA4 != 0) return -1;
    D_001EEFA4 = 1;
    lsn = D_001EEFB0[slot].x0;
    lsn += off >> 11;
    i = 0;
    n = size >> 11;

    goto check;
    do {
        if (func_001107D8(lsn, n, buf, D_001E9764) == 1) {
            break;
        }
        i++;
check:  ;
    } while (i <= D_001E9760);
    if (i > D_001E9760) {
        func_001119B8();
        D_001EEFA4 = 0;
        return -1;
    }
    D_001EF040 = size;
    return 0;
}
