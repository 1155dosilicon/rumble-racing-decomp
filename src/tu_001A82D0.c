void func_001A82D0(unsigned int a)
{
    *(volatile unsigned int *)0x1000B430 = a & 0x0FFFFFFF;
    *(volatile unsigned int *)0x1000B420 = 0;
    *(volatile unsigned int *)0x1000E010 = 0x10;
    *(volatile unsigned int *)0x1000B400 = 0x105;
}
