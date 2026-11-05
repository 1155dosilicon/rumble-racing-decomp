typedef struct T { int x0, x4; void (*x8)(struct T *); struct T *xc, *x10; } T;
extern T *D_001F0190, *D_001F018C;
void func_00121230(T *);
void func_00127BA0(T *t)
{
    if (t->x8 != 0) {
        t->x8(t);
    }
    if (t->x10 != 0) {
        t->x10->xc = t->xc;
    } else {
        D_001F0190 = t->xc;
        if (D_001F0190 != 0) {
            D_001F0190->x10 = 0;
        }
    }
    if (t->xc != 0) {
        t->xc->x10 = t->x10;
    } else {
        D_001F018C = t->x10;
        if (D_001F018C != 0) {
            D_001F018C->xc = 0;
        }
    }
    func_00121230(t);
}
