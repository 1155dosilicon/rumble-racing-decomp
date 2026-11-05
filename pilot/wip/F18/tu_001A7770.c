extern char D_001E8D50[], D_001E8D70[], D_001E8D80[], D_001E8D90[], D_001E8DA0[], D_001E8DB0[];
extern char D_001F30E0[16];
void func_0010BD60(int);
void func_001112D0(int);
void func_00111C10(int);
int func_0010E410(char *);
int func_0010E3C8(void);
void func_0010CEF8(void);
int func_001A78D0(char *);
void func_0010B950(char *, int);
int func_001A7770(void)
{
    func_0010BD60(0);
    func_001112D0(0);
    func_00111C10(1);
    while (!func_0010E410(D_001E8D50)) {}
    while (!func_0010E3C8()) {}
    func_0010BD60(0);
    func_001112D0(0);
    func_00111C10(1);
    func_0010CEF8();
    if (func_001A78D0(D_001E8D70) < 0) return -1;
    if (func_001A78D0(D_001E8D80) < 0) return -2;
    if (func_001A78D0(D_001E8D90) < 0) return -3;
    if (func_001A78D0(D_001E8DA0) < 0) return -4;
    if (func_001A78D0(D_001E8DB0) < 0) return -5;
    asm { .set noreorder; lui v1, 1; L1: di; sync.p; mfc0 v0, $12; and v0, v0, v1; bnez v0, L1; nop; }
    func_0010B950(D_001F30E0, 0x10);
    asm { ei; }
    return 0;
}
