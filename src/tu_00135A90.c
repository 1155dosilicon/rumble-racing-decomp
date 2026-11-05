extern void *D_001F0F18;
extern void *D_001F26E0;

void func_001BFE10(void *);
void func_001D7BB0(void);
void func_001CDD10(void);
void func_00173D20(void);
void func_00134A40(void);
void func_0015E9F0(void);
void func_001709C0(void *);
void func_001A9E60(void);
void func_001C2F60(void);
void func_001B9AD0(void);
void func_001AB430(void);
void func_001718E0(void);
void func_001498B0(void);

void func_00135A90(void)
{
    if (D_001F0F18 != 0) {
        func_001BFE10(D_001F0F18);
        D_001F0F18 = 0;
    }
    func_001D7BB0();
    func_001CDD10();
    func_00173D20();
    func_00134A40();
    func_0015E9F0();
    if (D_001F26E0 != 0) {
        func_001709C0(D_001F26E0);
    }
    func_001A9E60();
    func_001C2F60();
    func_001B9AD0();
    func_001AB430();
    func_001718E0();
    func_001498B0();
}
