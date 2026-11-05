extern char *D_001EEED0;
void func_001D3E70(int i, int a, int b, int c, char d, char e, char f) { char *p = D_001EEED0 + i * 0xD20; *(int *)(p + 0x1288) = a; *(int *)(p + 0x128C) = b; *(int *)(p + 0x1290) = c; p[0x1294] = d; p[0x1295] = e; p[0x1296] = f; }
