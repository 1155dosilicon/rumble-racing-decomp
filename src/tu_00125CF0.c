typedef struct { short x0, x2; int x4, x8; } S;
extern S D_001EFDC0[8];
int func_00125CF0(unsigned char i)
{
    S *s = &D_001EFDC0[i];
    if (s->x2 <= 0) {
        return -1;
    }
    return s->x0;
}
