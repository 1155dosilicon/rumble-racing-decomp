extern char *D_001EEED0;
static void func_001D0610(char *p) { p[0xB80] = 0; }
static void func_001D0B70(char *p, int x) { p[0xB80] = 1; *(int *)(p + 0xBA4) += x; }
static void func_001D25A0(char *p) { int x = *(int *)(p + 0xC84); if (x == -1) p[0xB30] = 5; else p[0xB30] = x; }
void func_001D25D0(char *p) { func_001D0610(p); *(int *)(p + 0xBA0) = 0; *(int *)(p + 0xBA4) = 0; *(int *)(p + 0xBA8) = 0; }
void func_001D4070(int i, int a, int b, int c, float f) { char *p = D_001EEED0 + i * 0xD20; *(int *)(p + 0x12B8) = a; *(int *)(p + 0x12C0) = b; *(int *)(p + 0x12C4) = c; *(float *)(p + 0x12BC) = f; func_001D25A0(p + 0x640); }
void func_001D43D0(int i, int a) { func_001D0B70(D_001EEED0 + i * 0xD20 + 0x640, a); }
