typedef struct { int a; char f; char pad[3]; } E; typedef struct { E e[0x101]; int pad; int n; } S;
void func_0016F270(S *p) { int i; for (i = 0; i < p->n; i++) { p->e[i].f = 0; } }
