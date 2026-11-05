typedef struct { short n; char p[0x5d]; unsigned char m; } C; typedef struct T { char p[0x10]; C *c; char q[0xc]; struct T *kid; struct T *next; } T;
void func_0012CFA0(T *t, unsigned mask, int on) { int i; T *k; if (on) { t->c->m |= mask; } else { unsigned nm = ~mask; t->c->m &= nm; } k = t->kid; for (i = 0; i < t->c->n; i++) { func_0012CFA0(k, mask, on); k = k->next; } }
