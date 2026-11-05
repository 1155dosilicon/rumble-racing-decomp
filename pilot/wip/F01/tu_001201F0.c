extern unsigned int D_001EEF80, D_001EEF84;
char *func_00118A28(int);
char *func_001201F0(unsigned int size, int align)
{
    char *raw, *p;
    unsigned int m;
    unsigned char a; int total; int pad;
    if (size == 0) {
        return 0;
    }
    if (align == 0) {
        align = (unsigned char)0x10;
    }
    a = align;
    pad = a - 1;
    total = pad + 9 + size;
    raw = func_00118A28(total);
    if (raw == 0) {
        return 0;
    }
    p = raw;
    m = (unsigned int)(p + 8) % a;
    if (m != 0) {
        m = a - m;
    }
    p += m;
    ((char **)p)[0] = raw;
    ((unsigned int *)p)[1] = size;
    p[size + 8] = pad;
    D_001EEF80 += total;
    D_001EEF84 = D_001EEF84 < D_001EEF80 ? D_001EEF80 : D_001EEF84;
    return p + 8;
}

