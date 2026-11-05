typedef struct {
    float x;
    float y;
    float z;
    int w;
} V;

typedef struct {
    float x0;
    float x4;
    float x8;
    float xC;
    float x10;
    int x14;
    int x18;
    int x1C;
} Pt;

typedef struct {
    V *a;
    char *b;
} Pair;

typedef struct {
    V pos;
    V vel;
} Em;

typedef struct {
    int x0;
    unsigned int x4;
    int x8;
    int n;
    int pad10[4];
    Pair arr[2];
    Em em[6];
    Pt *xF0;
    float xF4;
    float xF8;
} Node;

extern int D_001F4B90;
extern unsigned int D_001EF384;

void func_00120330(void *, void *, int);
void func_00121780(char *, float, float, float);
float func_00162670(int *, V *, int);

inline void vmadd3(void *a, void *b, float c, void *d)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        lqc2 vf10, 0x0(b)
        mfc1 t0, c
        qmtc2.ni t0, vf11
        vmove.w vf12, vf9
        vaddax.xyz ACC, vf9, vf0x
        vmaddx.xyz vf12, vf10, vf11x
        sqc2 vf12, 0x0(d)
        .set reorder
    }
}

inline void vmul3(void *a, float c, void *d)
{
    asm {
        .set noreorder
        lqc2 vf9, 0x0(a)
        mfc1 t0, c
        qmtc2.ni t0, vf11
        vmove.w vf12, vf9
        vmulx.xyz vf12, vf9, vf11x
        sqc2 vf12, 0x0(d)
        .set reorder
    }
}

void func_001C2A60(Node *s, float dt)
{
    int i;
    char *q;
    V *pts;
    int left;
    Pt *p;
    int size;

    size = (s->n << 4) + 0x120;
    pts = s->arr[D_001F4B90 ^ 1].a;
    q = s->arr[D_001F4B90 ^ 1].b;
    func_00120330(pts, s->arr[D_001F4B90].a, size);
    for (i = 0; i < 6; i++) {
        Em *e = &s->em[i];
        vmadd3(&e->pos, &e->vel, dt, &e->pos);
        func_00121780(q + i * 48, e->pos.x, e->pos.y, e->pos.z);
    }
    left = s->n;
    for (i = 0; i < s->n; i++) {
        p = &s->xF0[i];
        if (pts[i].y <= p->x10) {
            left--;
            pts[i].w = 0;
        } else {
            if (((D_001EF384 ^ i) & 0x1F) == 0) {
                p->x10 = func_00162670(&p->x14, &pts[i], 0);
                if (p->x14 == 0) {
                    p->x10 = 0.0f;
                }
            }
            p->x4 += s->xF4 * dt;
            vmul3(p, 1.0f - s->xF8 * dt, p);
            vmadd3(&pts[i], p, dt, &pts[i]);
        }
    }
    if (left == 0) {
        s->x4 |= 0x80000000;
    }
}
