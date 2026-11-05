char *func_001D5A80(char *p) { int i = *(int *)(p + 0x1180); char *r = p + i * 0xE0; *(int *)(p + 0x1180) = i == 0x13 ? 0 : i + 1; *(int *)(p + 0x1188) += 1; return r; }
