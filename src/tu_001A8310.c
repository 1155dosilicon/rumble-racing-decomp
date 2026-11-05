void func_001A8310(unsigned int a, unsigned int n)
{
    *(volatile unsigned int *)0x1000B010 = a & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B020 = (n << 10) >> 4;
    *(volatile unsigned int *)0x1000E010 = 8;
    *(volatile unsigned int *)0x1000B000 = 0x100;
}
