extern char *D_001EEED0; extern int func_001D37E0(char *);
int func_001D4400(int i, float f) { char *p = D_001EEED0 + i * 0xD20; *(float *)(p + 0x1298) = f; return func_001D37E0(p + 0x640); }
