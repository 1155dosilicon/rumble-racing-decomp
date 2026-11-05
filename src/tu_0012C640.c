typedef struct { unsigned a:1, b:1; } C; typedef struct { int p[7]; int x1c, x20; } G; extern G *D_001E9AB4;
void func_00109620(int); void func_00120330(int, int, int);
int func_0012C640(unsigned a, int n) { int p = D_001E9AB4->x1c + D_001E9AB4->x20 * 16;
 if (a >= 0x70000000 && n > 0x40) { func_00109620(0); *(volatile int *)0x1000D020 = n; *(volatile int *)0x1000D010 = p; *(volatile int *)0x1000D080 = a; ((volatile C *)0x1000E000)->b = 0; *(volatile int *)0x1000E010 = 0x100; *(volatile int *)0x1000D000 = 0x100; while (!(*(volatile int *)0x1000E010 & 0x100)) ; }
 else func_00120330(p | 0x30000000, a, n << 4);
 D_001E9AB4->x20 += n; return p; }
