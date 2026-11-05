typedef struct {
    int pad[3];
    int xC;
} S;

extern S D_00245410[];
extern int D_001F4B98;

int func_001C4BF0(int *p)
{
    int n;
    int i;
    int r;
    n = p[0];
    if (n < 0 || n > 0x12) {
        r = -1;
    } else {
        r = 2;
        if (n != 0) {
            r += (n + 1) / 2;
        }
        for (i = 0; i < p[0]; i++) {
            r += (p[i + 1] + 0x3FF) / 1024;
        }
    }
    return r;
}

void func_001C4C80(void)
{
    D_00245410->xC = 2;
}

int func_001C4C90(void)
{
    return D_00245410->xC;
}
