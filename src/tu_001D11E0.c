extern signed char D_001EE2C0[4][8][4]; extern void func_001D0C30(char *, int);
void func_001D11E0(char *p) {
  unsigned char a = p[0xB30], b = p[0xB31]; signed char *t; int i; 
  if (a != b) { t = D_001EE2C0[b][a]; for (i = 0; i < 4; i++) { func_001D0C30(p, *t); t++; } }
  p[0xB31] = p[0xB30];
}
