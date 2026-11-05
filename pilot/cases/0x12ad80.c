typedef struct N { struct N *next, *prev; } N;
void fn(N *n) { n->prev->next = n->next; n->next->prev = n->prev; n->prev = n; n->next = n; }
