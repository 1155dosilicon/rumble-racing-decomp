extern void *D_001F2460;
extern void *D_001F245C;
extern void *D_001F25F8;
extern void *D_001F25F4;
extern void *D_001F25F0;
extern int D_001F21D4;
extern int D_001F2464;

void *func_00121670(int, int, int);

void func_0016BC70(void)
{
    D_001F2460 = func_00121670(0x100, 0x190, 2);
    D_001F245C = func_00121670(0x100, 0x210, 2);
    D_001F25F8 = 0;
    D_001F25F4 = 0;
    D_001F25F0 = 0;
    D_001F21D4 = 0;
    D_001F2464 = 0;
}
