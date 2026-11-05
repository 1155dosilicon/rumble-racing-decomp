typedef struct { char p0[0xC]; float a0c; char p1[0x40 - 0x10]; char a40[0x10]; char a50[0x10]; char p2[0x20]; } T;
extern T D_001E5060[]; extern char *func_001D6770(int); extern void func_001D6790(char *, char *, char *); extern void func_001D66F0(char *, int, float, float, float);
void func_001D24A0(char *p, int i, char c, float f) {
  char *e = p + i * 12; char *q; char *s; T *t; float b = 0.5f;
  e[0xBC1] = c; q = e + 0xBC0;
  s = func_001D6770(*(int *)(e + 0xBC4));
  t = &D_001E5060[(unsigned char)*q]; func_001D6790(s, t->a40, t->a50);
  func_001D66F0(s, 0, D_001E5060[(unsigned char)*q].a0c, f, b);
}
