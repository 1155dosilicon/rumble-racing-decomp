typedef struct { char p[0x20]; unsigned char x20; char q[3]; } S;
extern S D_001EEFB0[4];
int func_00122160(void)
{
    int i;
    S *s = D_001EEFB0;
    for (i = 0; i < 4; i++, s++) {
        if (s->x20 == 0) {
            return i;
        }
    }
    return -1;
}
