typedef struct { char p0[0x34]; short x34; char x36; char p; int x38, x3c; } Q;
typedef struct { char p[0x30]; short x30, x32; char q[0x60]; char r[0x44]; } E;
extern int D_001EF9DC;
extern E D_001EF9E0[2];
extern unsigned char D_001EF9C4, D_001F21E4, D_001EF9BC;
int func_001AC610(void);
int func_00125200(int, int, int);
void func_001259C0(void);
inline void dbg(void) {}
void func_00125300(int a, int b)
{
    E *e = &D_001EF9E0[D_001EF9DC];
    int i;
    Q *q;
    if (D_001F21E4 < 5) {
        if (func_001AC610() == 0) { i = 0; return; }
        if (e->x30 <= 0 && !(D_001EF9C4 & 0x70)) {
            func_00125200(a, b, 0);
        } else {
            if (D_001EF9C4 & 0x40) {
                D_001EF9BC = 1;
            } else {
                func_001259C0();
            }
            i = e->x32 - 1;
            if (i < 0) {
                i = 7;
            }
            { int off = i * 12; q = (Q *)(off + (int)e); }
            q->x34 = a;
            q->x36 = 0;
            q->x3c = b;
            e->x32 = i;
            if (e->x30 < 8) {
                e->x30++;
            }
        }

    }
}
