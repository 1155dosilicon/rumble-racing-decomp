extern int D_001EEF9C;
extern int *D_001EEFA0;
int func_001211C0(int key)
{
    int hi = D_001EEF9C - 1;
    int *p = D_001EEFA0;
    int lo = 0;
    int mid;
    while (hi - lo >= 2) {
        mid = (lo + hi) / 2;
        if (p[mid] > key) hi = mid; else lo = mid;
    }
    return (p[hi] <= key) ? hi : lo;
}
