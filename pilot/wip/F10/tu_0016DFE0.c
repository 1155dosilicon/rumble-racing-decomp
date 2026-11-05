typedef struct {
    char pad0[0x30];
    float x30[4];
    float x40[4];
    char pad1[0x14];
    unsigned int x64;
    char pad2[7];
    unsigned char x6F;
    float x70[1][4];
} Shape;

inline void vsub4(void *d, void *a, void *b)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vsub.xyzw vf10, vf9, vf10
        sqc2 vf10, 0x0(d)
        .set reorder
    }
}

inline void vadd4(void *d, void *a, void *b)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        vadd.xyzw vf10, vf9, vf10
        sqc2 vf10, 0x0(d)
        .set reorder
    }
}

int func_0016DFE0(Shape *a0, float *a1, float a2)
{
    float mn[4];
    float mx[4];
    float v;
    float d2 = 0.0f;
    float r2 = a2 * a2;
    float *p;
    float *q;

    if (a0->x64 & 1) {
        p = a0->x70[a0->x6F];
        q = p + 4;
        vsub4(mn, p, q);
        vadd4(mx, p, q);
    } else {
        p = a0->x30;
        q = a0->x40;
        vsub4(mn, p, q);
        vadd4(mx, p, q);
    }

    v = a1[0];
    if (v < mn[0]) {
        d2 += (v - mn[0]) * (v - mn[0]);
    } else if (v > mx[0]) {
        d2 += (v - mx[0]) * (v - mx[0]);
    }

    v = a1[1];
    if (v < mn[1]) {
        d2 += (v - mn[1]) * (v - mn[1]);
    } else if (v > mx[1]) {
        d2 += (v - mx[1]) * (v - mx[1]);
    }

    v = a1[2];
    if (v < mn[2]) {
        d2 += (v - mn[2]) * (v - mn[2]);
    } else if (v > mx[2]) {
        d2 += (v - mx[2]) * (v - mx[2]);
    }

    if (d2 <= r2) {
        return 1;
    }
    return 0;
}
