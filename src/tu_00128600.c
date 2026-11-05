typedef struct { char p[0x34]; unsigned short id; char q[0x12]; } E; typedef struct { short a, n; int b, c; E *t; } O;
unsigned func_00128600(O *o, unsigned id) { unsigned i; for (i = 0; i < o->n; i++) { E *e = &o->t[i]; if (e->id == id) return i; } return 0x80000000; }
