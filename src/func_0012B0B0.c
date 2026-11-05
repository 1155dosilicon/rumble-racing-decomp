typedef struct { float a,pad,inv; } E; typedef struct { char pad[0x10]; E e[4]; } S;
void func_0012B0B0(S *p) { int i; E *e = p->e; for (i = 0; i < 3; i++, e++) { e->inv = 1.0f / (e[1].a - e->a); } }
