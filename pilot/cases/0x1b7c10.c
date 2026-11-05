typedef struct { int v[0x400]; int x,y,z; } S;
void fn(S *p) { int i; p->x = 0; p->y = 0; p->z = 0; for (i = 0; i < 0x400; i++) { p->v[i] = 0; } }
