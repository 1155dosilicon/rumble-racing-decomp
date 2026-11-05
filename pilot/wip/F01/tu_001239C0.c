typedef struct { int x0, x4, x8, xc, x10, x14; int x18; } P;
typedef struct { char p[0x14]; int x14, x18; char p1c[4]; int x20; char p24[0xc]; int x30, x34; char x38[4]; } S;
int func_00126AD0(void *, int, int, int);
P *func_00120E60(int, int, int);
void func_00120330(void *, void *, int);
int func_001239C0(P *d, S *s)
{
    int e;
    char *b;
    int ok;
    if (s->x18 == 0x43736163) {
        ok = 1;
        e = ((s->x30 + s->x34 + 3) & -4) + 8;
    } else {
        b = s->x38 + s->x30;
        e = 0;
        ok = func_00126AD0(s->x38, 0, -1, 0);
        if (ok != 0) {
            func_00126AD0(b, 0, -1, 0);
        }
    }
    if (ok != 0) {
        if (s->x18 == 0x74786620) {
            s->x14 = 1;
        }
        if (s->x18 == 0x43707972) {
            s->x14 = 1;
        }
        if (s->x18 == 0x43616374) {
            s->x14 = 1;
        }
        ok = (e + 0x34) & 0x3F;
        if (ok != 0) {
            ok = 0x40 - ok;
        } else {
            ok = 0;
        }
        d->x0 = (int)func_00120E60(s->x20 + (e + 0x34 + ok), s->x14, 0x40);
        ((P *)d->x0)->x14 = 0;
        d->x4 = 0;
        d = (P *)d->x0;
        func_00120330(&d->x18, &s->x14, e + 0x1C);
        d->x0 = (int)d + 0x34 + e + ok;
        d->x4 = 0;
        d->x8 = 0;
        d->xc = 0;
        d->x10 = 0;
    }
    return 0;
}
