extern int D_001F25FC;
extern void **D_001F2600;

void func_0016D7C0(void *);
void func_0016D8D0(void *, void *);

void func_0016D710(void)
{
    void **s2 = D_001F2600;
    int s3 = D_001F25FC - 1;
    void *s0 = *s2;
    void *s1;

    for (; s3 > 0; s3--, s2++, s0 = s1) {
        s1 = s2[1];
        if (s0 != 0) {
            func_0016D7C0(s0);
            if (s1 != 0) {
                func_0016D8D0(s0, s1);
            }
        }
    }
    if (s0 != 0) {
        s1 = *D_001F2600;
        func_0016D7C0(s0);
        if (s1 != 0) {
            func_0016D8D0(s0, s1);
        }
    }
}
