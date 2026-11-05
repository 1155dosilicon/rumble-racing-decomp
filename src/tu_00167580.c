typedef struct {
    int x00;
    int x04;
    int x08;
    int x0C;
    char x10;
    int x14;
    int x18;
    char x1C;
    unsigned char x1D;
} Spr;

extern Spr *D_001ED950;
extern long D_001F20A8;
extern long D_001F20A0;
extern unsigned char D_001F21E4;

void func_00122810(void);
long func_00163E60(int);
void func_0012C1B0(int);
void func_0012C210(int);
void func_00164CD0(void);
void func_001A0040(void);
void func_001647C0(void);
void func_00164D80(void);
void func_00183B50(void);
void func_001AB5F0(void);
void func_0012C460(void);
void func_00122760(void);

inline void spr_reset(void)
{
    Spr *p = D_001ED950;
    p->x10 = 0;
    p->x1C = 1;
    p->x14 = 0;
    p->x18 = 0;
    if (p->x1D) {
        while (!(*(volatile int *)0x1000E010 & 0x100))
            ;
        p->x1D = 0;
    }
    p->x00 = 0;
    p->x04 = 0x70000000;
    p->x08 = p->x04;
}

inline void spr_wait(void)
{
    Spr *p = D_001ED950;
    if (p->x1D) {
        while (!(*(volatile int *)0x1000E010 & 0x100))
            ;
        p->x1D = 0;
    }
}

void func_00167580(void)
{
    func_00122810();
    D_001F20A8 = func_00163E60(0);
    D_001F20A0 = func_00163E60(1);
    func_0012C1B0(0);
    func_0012C210(1);
    func_0012C1B0(1);
    func_0012C210(4);
    func_00164CD0();
    while (D_001F21E4 == 4) {
        func_001A0040();
        func_001647C0();
        spr_reset();
        func_00164D80();
        func_00183B50();
        func_001AB5F0();
        spr_wait();
    }
    func_001A0040();
    func_0012C460();
    func_00122760();
}
