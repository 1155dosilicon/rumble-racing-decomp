extern char D_001F0260[0x414]; extern char D_001FD0B0[]; extern void func_00120BB0(void); extern void func_001641B0(void); extern int func_00122840(int *, int *); extern void func_0012A950(char *, int, int); extern void func_0012B190(void); extern void func_001B9BC0(void); extern void func_0012BF20(void); extern void func_0012D750(void); extern void func_0016FC80(void); extern void func_001A8350(void);
void func_001CFEB0(void) {
  int b, a, i; char *p;
  func_00120BB0(); func_001641B0();
  func_0012A950(D_001F0260, 0x4000, func_00122840(&a, &b));
  p = D_001FD0B0;
  for (i = 0; i < 2; i++) { func_0012A950(p, b + 1, a); p += 0x414; }
  func_0012B190(); func_001B9BC0(); func_0012BF20(); func_0012D750(); func_0016FC80(); func_001A8350();
}
