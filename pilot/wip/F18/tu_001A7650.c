typedef struct { unsigned int x; } S;
void func_00123090(void);
int func_00123110(int);
int func_001A7650(int z, S *s)
{
    unsigned char a = 1;
    unsigned char b = a;
    int p0, p1;
    if (s) {
        a = s->x & 1;
        b = s->x & 2;
    }
    func_00123090();
    p0 = func_00123110(0);
    p1 = func_00123110(1);
    if (!a) {
        if (!(p0 & 0x800)) {
            if (!(p0 & 0x40)) s->x |= 1;
        }
        p0 = 0;
    }
    if (!b) {
        if (!(p1 & 0x800)) {
            if (!(p1 & 0x40)) s->x |= 2;
        }
        p1 = 0;
    }
    if ((p0 & 0x800) || (p0 & 0x40) || (p1 & 0x800) || (p1 & 0x40)) return 1;
    return 0;
}
