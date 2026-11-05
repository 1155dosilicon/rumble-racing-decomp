extern char *D_001EEED0; extern char D_001EEEC0[16]; extern char D_001E5060[]; extern void func_001D28E0(char *, char *); extern void func_001D28B0(char *, char *); extern void func_001D2810(char *, int);
void func_001D3C40(void) {
  { int i; char *t = D_001EEEC0; for (i = 0; i < 2; i++) { func_001D28E0(D_001EEED0 + i * 0x50 + 0x5A0, t); t += 8; } }
  { char *t = D_001E5060; int o; int i = 0; o = 0; for (; i < 18; i++) { func_001D28B0(D_001EEED0 + o, t); t += 0x80; o += 0x50; } }
  { int i; for (i = 0; i < 2; i++) func_001D2810(D_001EEED0 + i * 0xD20 + 0x640, i); }
}
