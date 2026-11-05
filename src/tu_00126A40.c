extern int *D_001F21C8;
void func_00126A40(int d)
{
    int i;
    int *p = D_001F21C8;
    for (i = 0; i < 32; i++, p++) {
        if (*p > 0) {
            int v = *p - d;
            if (v < 5) {
                v = 0;
            }
            *p = v;
        }
    }
}
