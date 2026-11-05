typedef struct N { struct N *next; } N; typedef struct { char pad[10]; unsigned short count; N *head; } P;
N *fn(P *p) { N *n = p->head; if (n) { p->head = n->next; p->count--; } return n; }
