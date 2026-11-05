typedef struct { char p[0x10]; int x10; short x14, x16, x18, x1a; } S;
typedef struct { int x0; S *x4; } A;
static void func_001277F0(A *a, int k, int v)
{
    S *s = a->x4;
    int n;
    switch (k) {
    case 0x46:
        if (v != 0) {
            if (s->x16 & 1) {
                s->x16 &= ~1;
                s->x10 = 0;
            }
        } else {
            s->x16 |= 1;
        }
        break;
    case 0x47:
        if (s->x1a < s->x14 && s->x18 != 0) {
            if (v != 0) {
                n = (s->x16 >> 8) & 0xF;
                s->x16 = s->x16 & 0xF0FF;
                s->x16 = s->x16 | ((n + 1) << 8);
            } else {
                n = (s->x16 >> 12) & 0xF;
                s->x16 = s->x16 & 0xFFF;
                s->x16 = s->x16 | ((n + 1) << 12);

            }
        }
        break;
    }
}

extern int *D_001F0188;
typedef struct { int *x2c; } X0;
typedef struct { char p[0x2c]; unsigned char *x2c; } Y;
typedef struct { int x0; Y *x4; } Z;

void func_001278E0(int id, int k, int v)
{
    int *p = D_001F0188;
    int i;
    Z **q = (Z **)(p + 1);
    for (i = p[0]; i > 0; i--) {
        Z *z = *q++;
        if (*(int *)z->x4->x2c == id) {
            func_001277F0((A *)z, k, v);
            return;
        }
    }
}

void func_00127940(int id, int k, int v)
{
    int *p = D_001F0188;
    int i;
    Z **q = (Z **)(p + 1);
    for (i = p[0]; i > 0; i--) {
        Z *z = *q++;
        if (z->x4->x2c[0x1d] == id) {
            func_001277F0((A *)z, k, v);
        }
    }
}
