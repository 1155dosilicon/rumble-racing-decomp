extern int D_001F208C;
extern char *D_001F2074;
extern char *D_001F2078;

void func_0019D630(float, float);
void func_001A4DD0(float);
void func_001A4D30(float, float);
void func_001A32F0(int, int, int, char *, int, int, int);

inline void set_scale(float y, float x)
{
    func_001A4D30(x, y);
}

void func_00167A20(unsigned char *a0)
{
    int x = (D_001F208C * 10) % 512;
    if (x > 255) {
        x = 511 - x;
    }
    if (*a0 == 0) {
        func_0019D630(182.0f, 294.0f);
        func_001A4DD0((float)x / 256.0f);
        func_001A4D30(2.0f, 0.5f);
        func_001A32F0(128 + x / 2, 128 + x / 2, 60, D_001F2078, 203, 289, 1);
        func_001A4D30(0.0f, 0.0f);
        func_001A4DD0(0.0f);
        func_001A32F0(130, 130, 130, D_001F2074, 304, 289, 1);
    } else {
        func_001A32F0(130, 130, 130, D_001F2078, 203, 289, 1);
        func_0019D630(271.0f, 294.0f);
        func_001A4DD0((float)x / 256.0f);
        set_scale(0.5f, 2.0f);
        func_001A32F0(128 + x / 2, 128 + x / 2, 60, D_001F2074, 304, 289, 1);
        func_001A4D30(0.0f, 0.0f);
        func_001A4DD0(0.0f);
    }
    D_001F208C++;
}
