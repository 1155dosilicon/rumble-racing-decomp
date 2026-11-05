typedef struct N { struct N *next; } N; typedef struct { int a; N *head; N *free; } L;
N *func_00155F50(L *l) { N *n = l->free; if (n) { l->free = n->next; n->next = l->head; l->head = n; } return n; }
