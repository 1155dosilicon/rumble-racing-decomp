extern char D_001F0260[0x414]; extern char D_001FD0B0[]; extern void func_001A8390(void); extern void func_0016FD20(void); extern void func_0012DD60(void); extern void func_0012C120(void); extern void func_0012B280(void); extern void func_0012A9E0(char *); extern void func_001641C0(void); extern void func_00120C30(void);
void func_001CFF60(void) {
  int i; char *p;
  func_001A8390(); func_0016FD20(); func_0012DD60(); func_0012C120(); func_0012B280();
  func_0012A9E0(D_001F0260);
  p = D_001FD0B0;
  for (i = 0; i < 2; i++) { func_0012A9E0(p); p += 0x414; }
  func_001641C0(); func_00120C30();
}
