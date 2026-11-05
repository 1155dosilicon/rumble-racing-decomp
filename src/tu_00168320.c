void func_001CED40(void *);

void func_00168320(int a0)
{
    void *p = *(void **)(a0 + 0x7C);
    if (p != 0) {
        func_001CED40(p);
    }
}
