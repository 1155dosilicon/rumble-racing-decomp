extern void *D_001F2600;

void func_00121230(void *);

void func_0016D670(void)
{
    if (D_001F2600 != 0) {
        func_00121230(D_001F2600);
        D_001F2600 = 0;
    }
}
