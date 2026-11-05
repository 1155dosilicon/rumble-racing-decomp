void func_0012C930(int);

void func_00169FC0(char *a0, unsigned int a1)
{
    int s1;
    char *start;
    start = a0;
    do {
        s1 = *(int *)(a0 + 4);
        if (*(int *)a0 == 0x4F626620) {
            func_0012C930(*(int *)(a0 + 0xC));
        }
        a0 += s1;
    } while ((unsigned int)(a0 - start) < a1);
}
