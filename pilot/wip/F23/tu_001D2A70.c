extern float D_001EE4F0, D_001EE4F4, D_001EE4F8, D_001EE4FC; extern char D_001EE470[0x80]; extern void func_001D2910(int, char *, int);
void func_001D2A70(int u, int a, float x, float y, float z, float w) { D_001EE4F0 = x; D_001EE4F4 = y; D_001EE4F8 = z; D_001EE4FC = w; func_001D2910(a, D_001EE470, 1); }
