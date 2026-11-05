extern char *D_001EEED0; extern unsigned char D_001E5068[]; extern void func_001D36F0(char *, int, float); extern void func_001D38C0(char *, int, float);
void func_001D42A0(int i, int c, float f) { char *q = D_001EEED0 + i * 0xD20 + 0x640; switch (D_001E5068[(unsigned char)c * 0x80]) { case 0: func_001D36F0(q, c, f); break; case 1: case 2: case 3: func_001D38C0(q, c, f); break; } }
