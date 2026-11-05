extern char *func_00120E60(int, int, int);
char *func_001CED00(void) { char *p = func_00120E60(0x25E0, 2, 0x10); if (!p) return 0; *(int *)(p + 0x2584) = 0; p[0x25D9] = 0; *(int *)(p + 0x2580) = 0; return p; }
