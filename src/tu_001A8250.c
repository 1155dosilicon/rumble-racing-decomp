void func_00108C70(int, int);
int func_001A8250(void)
{
    int r;
    *(volatile unsigned int *)0x10002000 = 0x40000000;
    func_00108C70(0, 0);
    r = (*(volatile unsigned int *)0x10002000 >> 24) & 0xFF;
    func_00108C70(0, 0);
    *(volatile unsigned int *)0x10002000 = 0x40000008;
    func_00108C70(0, 0);
    return r;
}
