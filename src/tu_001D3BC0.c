extern int func_001D6770(int); extern int func_001D6760(int);
void func_001D3BC0(char *p) { int i; unsigned char *e = (unsigned char *)p + 0xBB0; for (i = 0; i < *(int *)(p + 0xC3C); i++) { if (e[1]) { func_001D6760(func_001D6770(*(int *)(e + 4))); } e += 8; } }
