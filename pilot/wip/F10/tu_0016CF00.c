typedef struct {
    char pad0[0x60];
    float x60;
} Sub80;

typedef struct {
    char pad0[0x40];
    float x40;
    float x44;
    float x48;
    char pad1[0x34];
    Sub80 *x80;
    char pad2[0x40];
    short xC4;
    unsigned char xC6;
    unsigned char xC7;
    unsigned char xC8;
    char pad3[0xF];
    float xD8;
    char pad4[0x14];
    signed char xF0;
    char pad5[1];
    short xF2;
    char pad6[0x18];
    int x10C;
} Obj;

extern Obj *D_001F22A0[2];

inline int F(float f)
{
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline float dist_sq(float *a, float *b)
{
    float r;
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vsub.xyz vf10, vf10, vf9
        vmul.xyz vf10, vf10, vf10
        vaddy.x vf10, vf10, vf10y
        vaddz.x vf10, vf10, vf10z
        qmfc2.ni t0, vf10
        mtc1 t0, r
        sqrt.s r, r
        .set reorder
    }
    return r;
}

/* @rodata 0x001E8400 */
int func_0016CF00(Obj *a0, unsigned int a1)
{
    int i;
    float min_d;
    float d;

    switch (a1) {
    case 0:
        return a0->xC4;
    case 1:
        return F(a0->x40);
    case 2:
        return F(a0->x44);
    case 3:
        return F(a0->x48);
    case 4:
        return F(a0->xD8);
    case 5:
        min_d = 65536.0f;
        for (i = 0; i < 2; i++) {
            Obj *o = D_001F22A0[i];
            d = dist_sq(&a0->x40, &o->x40) - (a0->x80->x60 + o->x80->x60);
            if (d < min_d) {
                min_d = d;
            }
        }
        return (F(min_d) < 0) ? 0 : F(min_d);
    case 6:
        return a0->xC6;
    case 7:
        return a0->xC7;
    case 8:
        return a0->xC8;
    case 9:
        if (a0->xC6 == 1 || a0->xC6 == 7) {
            return a0->xF2 + 1;
        }
        break;
    case 10:
        if ((a0->xC6 == 1 || a0->xC6 == 7) && a0->x10C != 0) {
            return a0->xF0 + 1;
        }
        break;
    }
    return 0;
}
