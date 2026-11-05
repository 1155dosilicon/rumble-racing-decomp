typedef struct {
    int x0;
    int x4;
    short x8;
    unsigned short xA;
} Pool;

extern Pool *D_001F2460;
extern Pool *D_001F245C;

void *func_00121730(Pool *);
void *func_00120E60(int, int, int);

void *func_0016BB60(int a0)
{
    if (a0 < 0x190 && D_001F2460->xA > 0) {
        return func_00121730(D_001F2460);
    }
    if (a0 < 0x210 && D_001F245C->xA > 0) {
        return func_00121730(D_001F245C);
    }
    return func_00120E60(a0, 1, 0x10);
}
