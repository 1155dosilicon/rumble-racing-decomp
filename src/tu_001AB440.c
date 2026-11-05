typedef struct { char a; char pad[0x3F]; } C;
typedef struct { int x; char d[0x10]; char pad[0xCAC]; } RH;
typedef struct { int x; char pad0[0x10]; char k; char pad2[0xA2B]; C c[8]; char pad3[0x3D]; char m; char pad4[0x3F]; char n; char pad5[2]; } R;
extern R D_002400C0[];
extern volatile int D_001F36D8, D_001F31DC, D_001F31D8;
extern int D_001F31D4, D_001F22B8, D_001F36CC, D_001F31BC, D_001F36D4, D_001F36D0, D_001F3618, D_001F31C0;
extern char D_001F36C0[16];
extern char D_001F369C, D_001F36C4, D_001F36C6, D_001F36C9, D_001F36CB;
extern char D_001E8DD8[];
void func_00120330(void *, void *, int);
void func_001B6290(int, void *, int, int);
void func_001209B0(void *, int, int);
void func_001ACB90(void);
void func_001AC3C0(int);
void func_001AC4C0(int);
void func_001AC510(int);
void func_001AC570(int);
void func_001AC5C0(int);
void func_001AC620(int);
void func_001AD870(void);
int func_001A78D0(char *);
int func_001B6100(int, int);
void func_001ABD80(void);
int func_001AB860(void);
void func_001AB5C0(void);
static void func_001AB440(int i)
{
    R *r = &D_002400C0[i];
    int j;
    r->x = 0;
    r->k = 0;
    r->m = 0;
    r->n = 0;
    for (j = 0; j < 8; j++) r->c[j].a = 0;
}
void func_001ABA00(void);
void func_001AB4A0(void)
{
    if (D_001F31BC) return;
    func_001ACB90();
    D_001F369C = 0;
    func_001209B0(D_001F36C0, 0, 0x10);
    D_001F36D4 = 0;
    D_001F36D0 = 0;
    D_001F3618 = -1;
    func_001AB440(D_001F31D4);
    D_001F36D8 = 1;
    func_001AC3C0(1);
    func_001AC4C0(0x4B);
    func_001AC510(0x38);
    func_001AC570(0x40);
    func_001AC5C0(0x4B);
    func_001AC620(0x40);
    D_001F36C4 = 0;
    D_001F36C6 = 0;
    D_001F36C9 = 0;
    D_001F36CB = 0;
    D_001F36C0[0] = 0;
    D_001F31C0 = 0;
    func_001AD870();
    if (func_001A78D0(D_001E8DD8) >= 0 && func_001B6100(0x2800, (int)func_001ABD80) >= 0) {
        func_001ABA00();
        while (!func_001AB860()) {}
        D_001F31BC = 1;
    }
    if (!D_001F31BC) func_001AB5C0();
}
inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
void func_001ABA00(void)
{
    RH *r = (RH *)&D_002400C0[D_001F31D4];
    int w = 0;
    while (!D_001F36D8) {
        if (!w) w = 1;
    }
    D_001F36D8 = 0;
    D_001F36CC = F(0.25f * (float)D_001F22B8);
    func_00120330(r->d, D_001F36C0, 0x10);
    D_001F31DC = 0;
    D_001F31D8 = 1;
    func_001B6290(5, r, 0xCC0, 0);
    D_001F31D4 ^= 1;
    func_001AB440(D_001F31D4);
}
