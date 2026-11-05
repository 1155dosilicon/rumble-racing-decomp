int fn(char *p, int x, char c) { int i = *(int *)(p + 0xc40); char *e; *(int *)(p + 0xc40) = i + 1; e = p + i * 12; *(int *)(e + 0xbc4) = x; e[0xbc0] = c; e[0xbc1] = 0; return i; }
