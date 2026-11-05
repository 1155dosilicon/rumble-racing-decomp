typedef struct { int x0, x4, x8, xc; } S;
extern int D_001EEF88, D_001EEF8C, D_001EEF98, D_001EEF9C;
extern S *D_001EEFA0;
void func_001209B0(int, int, int);
void func_00120BB0(void)
{
    int n = D_001EEF88;
    func_001209B0(D_001EEF8C, 0, n);
    D_001EEFA0->x0 = D_001EEF8C;
    D_001EEFA0->x4 = D_001EEF8C;
    D_001EEFA0->x8 = D_001EEF8C + n;
    D_001EEFA0->xc = D_001EEFA0->x8;
    D_001EEF9C = 3;
    D_001EEF98 = 1;
}
