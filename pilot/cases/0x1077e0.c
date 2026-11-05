typedef struct { int a,b,c,d; } S; int fn(S *p) { return p->c = p->d; }
