typedef struct { int n; int i; int *v; } S;
int func_00134B70(S *p) { int r = p->v[p->i++]; if (p->i >= p->n) { p->i = 0; } return r; }
