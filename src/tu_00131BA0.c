typedef struct {
    char pad[0x20];
    float v20[4];
    int x30;
    unsigned int x34;
} S;

inline void vu_mul(float *b, float dt, float *out)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(b)
        mfc1 t0, dt
        qmtc2.ni t0, vf11
        vmulx.xyzw vf12, vf9, vf11x
        sqc2 vf12, 0x0(out)
        .set reorder
    }
}

void func_00131BA0(S *s, float *b, float *c, float dt)
{
    float tmp[4];
    float *p = s->v20;
    unsigned int flags = s->x34;

    vu_mul(b, dt, tmp);
    if (tmp[3] > 0.0f) {
        if (p[3] + tmp[3] >= c[3]) {
            p[3] = c[3];
            flags |= 0x8000000;
        } else {
            p[3] += tmp[3];
        }
    } else if (tmp[3] < 0.0f) {
        if (p[3] + tmp[3] <= c[3]) {
            p[3] = c[3];
            flags |= 0x8000000;
        } else {
            p[3] += tmp[3];
        }
    }

    if ((flags & 0x40000000) == 0) {
        if (tmp[2] > 0.0f) {
            if (p[2] + tmp[2] >= c[2]) {
                p[2] = c[2];
                flags |= 0x40000000;
            } else {
                p[2] += tmp[2];
            }
        } else if (tmp[2] < 0.0f) {
            if (p[2] + tmp[2] <= c[2]) {
                p[2] = c[2];
                flags |= 0x40000000;
            } else {
                p[2] += tmp[2];
            }
        }
    } else if ((flags & 0x20000000) == 0) {
        if (tmp[1] > 0.0f) {
            if (p[1] + tmp[1] >= c[1]) {
                p[1] = c[1];
                flags |= 0x20000000;
            } else {
                p[1] += tmp[1];
            }
        } else if (tmp[1] < 0.0f) {
            if (p[1] + tmp[1] <= c[1]) {
                p[1] = c[1];
                flags |= 0x20000000;
            } else {
                p[1] += tmp[1];
            }
        }
    } else if ((flags & 0x10000000) == 0) {
        if (tmp[0] > 0.0f) {
            if (p[0] + tmp[0] >= c[0]) {
                p[0] = c[0];
                flags |= 0x10000000;
            } else {
                p[0] += tmp[0];
            }
        } else if (tmp[0] < 0.0f) {
            if (p[0] + tmp[0] <= c[0]) {
                p[0] = c[0];
                flags |= 0x10000000;
            } else {
                p[0] += tmp[0];
            }
        }
    }
    s->x34 = flags;
}
