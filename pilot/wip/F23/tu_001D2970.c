typedef struct { char p[9]; signed char x9; char q[0x80 - 10]; } T; extern T D_001E5060[];
int func_001D2970(char *p, unsigned char c) {
  char *e; unsigned char v; int i; char x; T *t;
  v = D_001E5060[c].x9; e = p + 0xBC0; t = D_001E5060;
  for (i = 0; i < *(int *)(p + 0xC40); i++, e += 12) {
    x = t[(unsigned char)*e].x9;
    if (v != 0 && (unsigned char)x != 0 && v == (unsigned char)x) return i;
  }
  return -1;
}
