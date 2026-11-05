typedef struct { char p0[0x14]; float a14; float a18; char p1[0x20 - 0x1C]; char a20[0x10]; char a30[0x10]; char p2[0x20]; char a60[0x10]; char a70[0x10]; } T;
extern T D_001E5060[]; extern char *func_001D6770(int); extern void func_001D6790(char *, char *, char *); extern void func_001D66F0(char *, int, float, float, float);
void func_001D2380(char *p, int i, unsigned char c) {
  char *e = p + i * 8; char *q; char *s; T *t;
  e[0xBB1] = c; q = e + 0xBB0;
  s = func_001D6770(*(int *)(e + 0xBB4));
  switch (c) {
  case 4: t = &D_001E5060[(unsigned char)*q]; func_001D6790(s, t->a20, t->a30); func_001D66F0(s, 1, D_001E5060[(unsigned char)*q].a18, 0.0f, 0.0f); break;
  case 3: { float a, b; unsigned char n; t = &D_001E5060[(unsigned char)*q]; func_001D6790(s, t->a60, t->a70); a = 1.0f; n = *q; b = 0.5f; func_001D66F0(s, 0, D_001E5060[n].a14, a, b); } break;
  }
}
