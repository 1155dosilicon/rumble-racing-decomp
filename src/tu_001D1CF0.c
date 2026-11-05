#pragma cplusplus on
extern "C" {
typedef struct { int *p; int a, b, c, d; } R; extern R D_001F1CA0[]; extern int D_001EDB40[64]; extern char func_001D01A0(char *); extern void func_001D05B0(char *, int); extern void func_001D0AE0(char *, char *);
inline bool cond(char *p) {
  if ((unsigned char)func_001D01A0(p) >= 3) {
    if (*(int *)((char *)D_001F1CA0[*(int *)(p + 0xC90)].p + 0x10C)) return true;
    if (D_001EDB40[(unsigned char)p[0xC47]] & 0x400) return true;
    return false;
  }
  return false;
}
void func_001D1CF0(char *p) { char b[128]; if (cond(p)) { func_001D05B0(b, *(int *)(p + 0xBA0)); func_001D0AE0(p, b); } }
}
