extern void func_001D4440(char *); extern void func_001D5F50(char *, char *); extern void func_001D5840(char *, float);
void func_001D6250(char *p, float f) { *(float *)(p + 0x48) += f; func_001D4440(p); func_001D5F50(p + 0x24, p); func_001D5840(p, f); }
