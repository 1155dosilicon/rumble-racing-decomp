typedef struct { int x0, x4, x8; char p[0x10]; int x1c, x20, x24, x28; char q[0xac]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern int D_001EFB98;
extern volatile signed char D_001EF9D5;
void func_001259C0(void);
void func_00124820(void);
void func_00121720(int);
int func_00125E30(int);
void func_00125D70(void)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    int id = e->x0;
    e->x0 = -1;
    func_001259C0();
    func_00124820();
    e->x4 = 0;
    e->x8 = 0;
    e->x1c = 0;
    e->x20 = 0;
    e->x24 = 0;
    e->x28 = 0;
    if (D_001EFB98 != 0) {
        func_00121720(D_001EFB98);
        D_001EFB98 = 0;
    }
    while (D_001EF9D5 != 0) {
    }
    e->x0 = id;
    func_00125E30(D_001EF9DC);
    e->x0 = -1;
}
