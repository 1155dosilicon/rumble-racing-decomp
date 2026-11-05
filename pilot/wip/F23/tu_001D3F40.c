extern char *D_001EEED0; extern int D_001EDB40[64];
static char func_001D01A0(char *p) { return p[0xC46]; }
void func_001D3F40(int i, char c) {
  char *e = D_001EEED0 + i * 0xD20; int t; char *q; char x;
  e[0x1287] = c; t = D_001EDB40[(unsigned char)e[0x1287]];
  e[0x12C9] = (t & 1) ? 1 : 0; e[0x12CA] = (t & 2) ? 1 : 0; e[0x12CC] = (t & 0x80) ? 1 : 0; e[0x12CD] = (t & 0x100) ? 1 : 0;
  q = e + 0x640;
  if (t & 0x400) { if ((unsigned char)func_001D01A0(q) < 3) x = 0; else x = 1; q[0xC8B] = x; } else { q[0xC8B] = 0; }
}
