extern int D_001EEFA4, D_001EF040;
extern void (*D_001EF044)(int, int);
int func_001119B8(void);
void func_001220E0(unsigned char a)
{
    int r;
    if (D_001EEFA4 == 0) return;
    switch (a) {
    case 1:
        break;
    default:
        return;
    }
    D_001EEFA4 = 0;
    if (D_001EF044 != 0) {
        r = func_001119B8();
        if (r != 0) D_001EF040 = -1;
        D_001EF044(D_001EF040, r);
    }

}
