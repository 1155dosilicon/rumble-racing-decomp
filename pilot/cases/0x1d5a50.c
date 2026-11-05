typedef struct { char pad[0x1184]; int r; int c; } S;
void fn(S *p) { p->r = (p->r == 19) ? 0 : p->r + 1; p->c--; }
