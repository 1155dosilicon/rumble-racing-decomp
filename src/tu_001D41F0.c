extern char *D_001EEED0; extern void func_001D01B0(char *); extern void func_001D2E70(char *, int, int); extern void func_001D2A90(char *, int);
void func_001D41F0(int i, int x) { char *s; char *q = D_001EEED0 + i * 0xD20 + 0x640; s = q + x * 8 + 0xBB0; func_001D2E70(q, *(int *)(s + 4), x); func_001D01B0(s); func_001D2A90(q, x); }
