typedef struct { char pad[0x20]; float x; } T;
extern void func_001D4F10(char *, float);
inline float g(T *p) { return p->x; }
void func_001D6070(T *a, char *b) { func_001D4F10(b + 0x11F0, g(a)); }
