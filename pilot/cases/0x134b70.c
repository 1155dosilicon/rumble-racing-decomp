typedef struct { int n; int i; int *v; } S;
int fn(S *p) { int r = p->v[p->i++]; if (p->i >= p->n) { p->i = 0; } return r; }
