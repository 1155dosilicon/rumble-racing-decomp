typedef struct { char p[0x80]; float f[4]; } U; extern U D_001EE3C0; extern void func_001D2910(int, U *, int);
void func_001D2A50(int u, int a, float x, float y, float z, float w) { D_001EE3C0.f[0] = x; D_001EE3C0.f[1] = y; D_001EE3C0.f[2] = z; D_001EE3C0.f[3] = w; func_001D2910(a, &D_001EE3C0, 1); }
