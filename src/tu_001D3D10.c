typedef struct { char p[0x640]; char x[0xD20 - 0x640]; } E; extern E *D_001EEED0; extern void func_001D28A0(char *);
void func_001D3D10(void) { int i; for (i = 0; i < 2; i++) func_001D28A0(D_001EEED0[i].x); }
