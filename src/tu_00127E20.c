typedef struct O { char p[0xc]; struct O *next; char q[0xc]; int a, b; } O;
extern O *D_001F0190;
void func_00121230(void *);
void func_00127E20(O *x) { O *o; for (o = D_001F0190; o; o = o->next) { if (o->a == x->a && o->b == x->b) break; } func_00121230(x); }
