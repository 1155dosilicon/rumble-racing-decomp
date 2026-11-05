typedef struct {
    void (*f0)(void);
    float f4;
    float f8;
    float fc;
    float f10;
    float f14;
    int x18;
    int x1c;
    float f20;
    float f24;
    float f28;
    float f2c;
    float f30;
    float f34;
    char pad[0x18];
    int x50;
    char x54;
    int x58;
} S;

extern void *D_001F0F18;

void func_00171840(void);
void func_0015E970(void);
void func_00134A40(void);
void func_00173D10(void);
void func_001AB420(void);
void func_001B9AC0(void);
void func_001C2F50(void);
void func_001A9E50(void);
void func_001CDD00(void);
void func_001D7BA0(void);
void func_001498A0(void);
void func_001C0440(void);
void *func_001BF720(S *);

void func_00135980(void)
{
    S s;

    func_00171840();
    func_0015E970();
    func_00134A40();
    func_00173D10();
    func_001AB420();
    func_001B9AC0();
    func_001C2F50();
    func_001A9E50();
    func_001CDD00();
    func_001D7BA0();
    func_001498A0();
    s.f0 = func_001C0440;
    s.f4 = 0.1875f;
    s.f8 = 0.0f;
    s.fc = 3.14159274f;
    s.f10 = 0.0f;
    s.f14 = 6.28318548f;
    s.x18 = 10;
    s.x1c = 19;
    s.f20 = 0.991999984f;
    s.f24 = 0.810000002f;
    s.f28 = 0.0f;
    s.f2c = 0.100000001f;
    s.f30 = 0.0f;
    s.f34 = 1.0f;
    s.x54 = 2;
    s.x58 = -1;
    s.x50 = 1;
    D_001F0F18 = func_001BF720(&s);
}
