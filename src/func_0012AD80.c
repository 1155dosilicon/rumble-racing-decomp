typedef struct N { struct N *next, *prev; } N;
void func_0012AD80(N *n) { n->prev->next = n->next; n->next->prev = n->prev; n->prev = n; n->next = n; }
