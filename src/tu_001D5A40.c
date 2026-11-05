typedef struct { char pad[0x18]; float x,y,z; } S;
static void func_001D5A40(S *p, float x, float y, float z) { p->x = x; p->y = y; p->z = z; }
extern void func_001D61A0(char *, float, float, float);
void func_001D6220(char *p, float x, float y, float z) { func_001D5A40((S *)p, x, y, z); func_001D61A0(p + 0x24, x, y, z); }
