typedef struct { char p0[0x34]; short x34; char x36; char p; int x38, x3c; } Q;
typedef struct { char p[0x30]; short x30, x32; char q[0x60]; char r[0x44]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001EF9C4, D_001F21E4;
int func_001AC610(void);
int func_00125200(int a, int b, int c)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    Q *q;
    if (c != 0) {
        if (e->x30 > 0) {
            return 0;
        }
        if (D_001EF9C4 & 0x70) {
            return 0;
        }
    }
    if (D_001F21E4 >= 5 || func_001AC610() == 0) {
        return 0;
    }
    if (e->x30 >= 8) {
        return 0;
    }
    { int off = ((e->x32 + e->x30) & 7) * 12; q = (Q *)(off + (int)e); }
    q->x34 = a;
    q->x36 = 0;
    q->x3c = b;
    e->x30++;
    return 1;
}
