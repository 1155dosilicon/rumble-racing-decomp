typedef struct N { struct N *next; } N; typedef struct { char pad[10]; unsigned short count; N *head; } P;
void fn(P *p, N *n) { n->next = p->head; p->head = n; p->count++; }
