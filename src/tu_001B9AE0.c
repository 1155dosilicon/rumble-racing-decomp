extern char D_001D8730[];
extern void func_00100AB0(int, int);

void func_001B9AE0(void) {
    *(volatile int *)0x10009020 = 0;
    *(volatile int *)0x10009030 = ((unsigned int)D_001D8730) & 0x0FFFFFFF;
    *(volatile int *)0x1000E010 = 2;
    *(volatile int *)0x10009000 = 0x145;
    func_00100AB0(0, 0);
}

void func_001B9B30(void) {
    *(volatile __int128 *)0x70000000 = 0;
    *(volatile int *)0x70000000 = 0x70000001;
    *(volatile int *)0x70000010 = 0;
    *(volatile int *)0x70000014 = 0x10000000;
    *(volatile int *)0x70000018 = 0x03000080;
    *(volatile int *)0x7000001C = 0x020001C0;
    *(volatile int *)0x10009020 = 0;
    *(volatile int *)0x10009030 = 0xF0000000;
    *(volatile int *)0x1000E010 = 2;
    *(volatile int *)0x10009000 = 0x105;
    func_00100AB0(0, 0);
}

void func_001B9BC0(void) {
    func_001B9AE0();
    func_001B9B30();
    *(int *)0x1100C450 = 0x8004;
    *(int *)0x1100C454 = 0x300EC000;
    *(int *)0x1100C458 = 0x412;
    *(int *)0x1100C45C = 0;
    *(int *)0x1100C5E0 = 0x8004;
    *(int *)0x1100C5E4 = 0x300EC000;
    *(int *)0x1100C5E8 = 0x412;
    *(int *)0x1100C5EC = 0;
    *(int *)0x1100C7A0 = 0x43000000;
    *(int *)0x1100C7A4 = 0x43000000;
    *(int *)0x1100C7A8 = 0x43000000;
    *(int *)0x1100C7AC = 0x43000000;
}
