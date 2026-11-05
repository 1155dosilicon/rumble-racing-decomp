typedef struct { char p[0x10]; int x10, x14, x18, x1c; } G;
extern G *D_001F21C0;
extern int *D_001F21C4, *D_001F21C8, *D_001F21CC;
extern unsigned char D_001F015C;
int func_00127E70(void);
void func_001268A0(void);
void func_001268E0(void)
{
    int i;
    D_001F21C0->x10 = func_00127E70() % 1000;
    D_001F21C0->x14 = func_00127E70() % 1000;
    D_001F21C0->x18 = func_00127E70() % 1000;
    D_001F21C0->x1c = func_00127E70() % 1000;
    for (i = 0; i < 32; i++) {
                { int x = func_00127E70() % 1000; int *t = D_001F21C4; t[i] = x; }

    }
    for (i = 0; i < 100; i++) {
        D_001F21CC[i] = 0;
    }
    for (i = 0; i < 32; i++) {
        D_001F21C8[i] = -10;
    }
    func_001268A0();
    D_001F015C = 0;
}
