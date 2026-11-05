int func_001D2A20(char *p, int x, char c) { int i = *(int *)(p + 0xC3C); char *e; *(int *)(p + 0xC3C) = i + 1; e = p + i * 8; *(int *)(e + 0xBB4) = x; e[0xBB0] = c; e[0xBB1] = 0; return i; }
