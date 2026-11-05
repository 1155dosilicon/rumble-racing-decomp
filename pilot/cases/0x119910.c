typedef struct N { struct N *next; int k; } N; typedef struct { char pad[0x4c]; N **t; } S;
void fn(S *p, N *n) { if (n) { int k = n->k; N **t = p->t; N **b = t + k; n->next = *b; *b = n; } }
