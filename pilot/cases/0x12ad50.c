typedef struct N { struct N *next, *prev; } N;
void fn(N *a, N *b) { if (a) { b->next = a; b->prev = a->prev; if (a->prev) { a->prev->next = b; } a->prev = b; } }
