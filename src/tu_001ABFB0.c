typedef struct { char c; char p[0x3F]; } C;
typedef struct { int x; char pad[0x3C]; C c[1]; } R;
typedef struct { char b[0xCC0]; } RS;
extern RS D_002400C0[];
extern int D_001F31D4;
void func_001209B0(void *, int, int);
C *func_001ABFB0(int cmd)
{
    R *r = (R *)&D_002400C0[D_001F31D4];
    C *p;
    r->x++;
    if (r->x > 40) {
        r->x--;
        return 0;
    }
    p = &r->c[r->x - 1];
    func_001209B0(p, 0, 0x40);
    p->c = cmd;
    return p;
}
