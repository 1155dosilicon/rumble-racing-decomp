extern char *D_001EEED0; extern void func_001D01B0(char *); extern void func_001D2E70(char *, int, int); extern void func_001D3A50(char *, int, int);
void func_001D4340(int i, int x, int y) { char *e; char *q = D_001EEED0 + i * 0xD20 + 0x640; e = q + x * 8 + 0xBB0; func_001D01B0(e); func_001D2E70(q, *(int *)(e + 4), x); func_001D3A50(q, x, y); }
