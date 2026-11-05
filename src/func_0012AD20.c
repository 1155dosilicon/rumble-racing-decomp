typedef struct N { struct N *next, *prev; } N;
void func_0012AD20(N *a, N *b) { if (a) { b->next = a->next; b->prev = a; if (a->next) { a->next->prev = b; } a->next = b; } }
