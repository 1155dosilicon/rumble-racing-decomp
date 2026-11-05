typedef struct { signed char id; char pad[3]; int v; } E; typedef struct { char pad[0x138]; E e[4]; } S;
void func_0017F2E0(S *p, int id) { int i; for (i = 0; i < 4; i++) { if (p->e[i].id == id) { p->e[i].v = 0; } } }
