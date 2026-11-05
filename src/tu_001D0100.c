extern void func_001CFFF0(void); extern void func_001D0090(void *, int); extern void func_001CC950(int, int); extern void func_001D0020(void);
void func_001D0100(void (*a)(int), void (*b)(int), void *c, int d) { func_001CFFF0(); a(d); func_001D0090(c, d); func_001CC950(1, 1); b(d); func_001D0020(); }
