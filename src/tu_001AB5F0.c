typedef struct { char pad[0xB0]; int id; } V;
extern int D_001F31C0, D_001F21D8, D_001F36D4, D_001F3618, D_001F3614;
extern float D_001F20E0[4];
extern unsigned char D_001F21BE;
extern V *D_001F3610;
void func_001AC1C0(unsigned short, float *, float, float);
void func_001AC190(unsigned short, int);
void func_001AB860(void);
void func_001263D0(void);
int func_001B68C0(void);
void func_001AC770(int);
void func_001AB720(void);
void func_001AD080(void);
void func_001ACC30(void);
void func_001ACA20(void);
void func_001AC910(int);
void func_001ABA00(void);
void func_001AB5F0(void)
{
    if (D_001F31C0) {
        if (D_001F21D8 > 0) {
            if (D_001F20E0[3] != 0.0f) func_001AC1C0(D_001F21D8, D_001F20E0, 4.0f, 1.0f);
            else func_001AC190(D_001F21D8, -1);
        }
        D_001F21D8 = 0;
        func_001AB860();
        func_001263D0();
        if (D_001F36D4 && func_001B68C0()) func_001AC770(0);
        func_001AB720();
        if (D_001F21BE) func_001AD080();
        else func_001ACC30();
        if (D_001F3618 != -1) {
            if (D_001F3610->id != D_001F3614) func_001ACA20();
            else func_001AC910(0x15);
        }
        func_001ABA00();
    }
}
