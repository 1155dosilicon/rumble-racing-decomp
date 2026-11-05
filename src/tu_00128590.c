typedef struct { char p[0x14]; int x14; void *x18, *x1c; } A;
extern char D_001F0260[8]; void func_00121230(void *); void func_0012AAF0(void *, int);
void func_00128590(A *a) { if (a->x18) func_00121230(a->x18); if (a->x1c) func_00121230(a->x1c); if (a->x14) func_0012AAF0(D_001F0260, a->x14); func_00121230(a); }
