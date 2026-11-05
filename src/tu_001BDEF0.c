typedef union {
    __int128 q;
    unsigned long d[2];
    unsigned int w[4];
    float f[4];
} Q;

typedef struct {
    __int128 v[4];
    struct {
        unsigned int s;
        unsigned int pad0;
        unsigned int t;
        unsigned int flag;
    } st[4];
} InQuad;

extern Q *func_0012C750(int);
extern void func_0012C770(int);

unsigned int func_001BDEF0(Q *buf, unsigned int a1, InQuad *in, int count, Q *col) {
    unsigned int max_qw;
    Q *p;
    Q *base;
    int bytes;

    if (buf != 0) {
        max_qw = a1;
        p = buf;
        base = buf;
    } else {
        max_qw = 12000;
        p = func_0012C750(12000);
        base = p;
    }

    while (count != 0) {
        int n = count < 16 ? count : 15;
        Q *p0;
        Q *p1;
        int i;

        count -= n;
        if (((unsigned int)((int)p - (int)base) >> 4) + n * 12 + 4 > max_qw) {
            break;
        }

        p[0].q = 0;
        p[0].w[3] = ((n * 12 + 2) << 16) | 0x6C008000;
        p[1].q = 1;
        p[2].d[0] = (long)(n << 2) | 0x3002400000008000L;
        p0 = p + 3;
        p[2].d[1] = 0x412;
        p1 = (Q *)((n << 6) + (int)p) + 3;
        p = (Q *)((int)p1 + (n << 6));

        for (i = 0; i < n; i++) {
            p0[0].q = in->v[0];
            p1[0].w[0] = in->st[0].s;
            p1[0].w[1] = in->st[0].t;
            p1[0].f[2] = 1.0f;
            p[0].q = col->q;

            p0[1].q = in->v[1];
            p1[1].w[0] = in->st[1].s;
            p1[1].w[1] = in->st[1].t;
            p1[1].f[2] = 1.0f;
            p[1].q = col->q;

            p0[2].q = in->v[3];
            p1[2].w[0] = in->st[3].s;
            p1[2].w[1] = in->st[3].t;
            p1[2].f[2] = 1.0f;
            p[2].q = col->q;
            p[2].w[2] |= 1;

            p0[3].q = in->v[2];
            p1[3].w[0] = in->st[2].s;
            p1[3].w[1] = in->st[2].t;
            p1[3].f[2] = 1.0f;
            p[3].q = col->q;
            if (in->st[0].flag != 0) {
                p[3].w[2] |= 1;
            }

            p0 += 4;
            p1 += 4;
            p += 4;
            in++;
        }

        p[0].q = 0;
        p[0].w[3] = 0x17000000;
        p++;
    }

    bytes = (int)p - (int)base;
    max_qw = (unsigned int)bytes >> 4;
    if (buf == 0) {
        func_0012C770(max_qw);
    }
    return max_qw;
}

void func_001BE120(Q *v_in, Q *c_in, int count) {
    Q *p = func_0012C750(12000);
    Q *base = p;

    while (count != 0) {
        int n = count < 61 ? count : 60;
        Q *p0;
        int i;

        p[0].w[0] = 0;
        p[0].w[1] = 0;
        p[0].w[2] = 0;
        p[0].w[3] = ((n * 3 + 2) << 16) | 0x6C008000;
        p[1].w[0] = 1;
        p[1].w[1] = 0;
        p[1].w[2] = 0;
        p[1].w[3] = 0;
        p[2].d[0] = (long)n | 0x3002400000008000L;
        p0 = p + 3;
        p[2].d[1] = 0x412;
        p = (n + (n + p)) + 3;
        count -= n;

        for (i = 0; i < n; i++) {
            p0->q = v_in->q;
            p->q = c_in->q;
            if (i >= 2) {
                p->w[2] |= 1;
            } else {
                p->w[2] &= ~1;
            }
            p0++;
            p++;
            v_in++;
            c_in++;
        }

        p[0].w[0] = 0;
        p[0].w[1] = 0;
        p[0].w[2] = 0;
        p[0].w[3] = 0x17000000;
        p++;
    }

    func_0012C770((unsigned int)((int)p - (int)base) >> 4);
}
