typedef struct O { char p[0xc]; struct O *next; char q[0xc]; int a, b; } O;
extern O *D_001F0190;
O *func_00127C90(int a, int b) { O *o; for (o = D_001F0190; o; o = o->next) { if (o->a == a && o->b == b) return o; } return 0; }
O *func_00127CE0(int a, int b) { O *o; for (o = D_001F0190; o; o = o->next) { if (o->a == a && o->b == b) return o; } return 0; }
