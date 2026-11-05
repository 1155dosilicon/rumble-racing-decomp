extern char *D_001EEED0; extern void func_001D2F50(char *, int, int); extern void func_001D2BF0(char *, int);
void func_001D40E0(int i, int x) { char *q = D_001EEED0 + i * 0xD20 + 0x640; func_001D2F50(q, *(int *)(q + x * 12 + 0xBC4), x); func_001D2BF0(q, x); }
