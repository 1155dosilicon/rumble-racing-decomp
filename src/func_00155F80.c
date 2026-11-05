typedef struct N { struct N *next; } N; typedef struct { int a; N *head; N *free; } L;
void func_00155F80(L *l, N *prev, N *n) { if (prev) { prev->next = n->next; } else { l->head = n->next; } n->next = l->free; l->free = n; }
