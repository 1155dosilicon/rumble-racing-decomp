extern char *D_001EEED0; extern void func_001D01B0(char *); extern void func_001D2E70(char *, int, int);
void func_001D4160(int i) { int j; char *e; char *q = D_001EEED0 + i * 0xD20 + 0x640; e = q + 0xBB0; for (j = 0; j < *(int *)(q + 0xC3C); j++) { func_001D01B0(e); func_001D2E70(q, *(int *)(e + 4), j); e += 8; } *(int *)(q + 0xC3C) = 0; }
