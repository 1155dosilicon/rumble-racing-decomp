extern void func_00123090(void); extern void func_001D0050(void); extern void func_00122760(void); extern void func_0012B700(void); extern void func_0012C370(void);
void func_001D0090(int (*f)(int), int a) {
  for (;;) { func_00123090(); func_001D0050(); if (!f(a)) break; func_00122760(); func_0012B700(); func_0012C370(); }
}
