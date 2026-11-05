typedef struct {
    __int128 q0;
    __int128 q1;
    __int128 q2;
} HdrQ;

typedef struct {
    __int128 pos;
    float dt;
    int pad[3];
} HistEntry;

typedef struct Elem {
    union {
        HdrQ q;
        struct {
            float c[4];
            float pos[4];
            float max_time;
        } f;
    } hdr;
    int ic[4];
    HistEntry hist[20];
    struct Elem *next;
    signed char head_idx;
    signed char tail_idx;
    signed char count;
    char pad;
    int last_frame;
    float total_time;
} Elem;

typedef struct {
    Elem elems[500];
    Elem *head;
    int frame;
    unsigned char reset;
} SubBuf;

typedef struct {
    SubBuf *bufs;
    int idx;
    SubBuf *cur;
    int count;
} TrailMgr;

extern TrailMgr *D_001ED8E8;
extern SubBuf *func_00120E60(int, int, int);
extern void func_00121230(void *);

inline int F(float f) {
    int r;
    asm {
        cvt.w.s f8, f
        mfc1 r, f8
    }
    return r;
}

inline void vmat4_load(float *m) {
    asm {
        .set noreorder
        lqc2 vf1, 0x0(m)
        lqc2 vf2, 0x10(m)
        lqc2 vf3, 0x20(m)
        lqc2 vf4, 0x30(m)
        .set reorder
    }
}

inline void vmat4_apply(float *dst, float *v) {
    asm {
        .set noreorder
        lqc2 vf9, 0x0(v)
        vmulax.xyzw ACC, vf1, vf9x
        vmadday.xyzw ACC, vf2, vf9y
        vmaddaz.xyzw ACC, vf3, vf9z
        vmaddw.xyzw vf10, vf4, vf9w
        sqc2 vf10, 0x0(dst)
        .set reorder
    }
}

void func_001BE3A0(void) {
    int i;
    D_001ED8E8->bufs = func_00120E60(0xAFCA0, 2, 0x10);
    D_001ED8E8->count = 0;
    D_001ED8E8->idx = 0;
    D_001ED8E8->cur = D_001ED8E8->bufs;
    for (i = 0; i < 2; i++) {
        SubBuf *b = &D_001ED8E8->bufs[i];
        b->frame = 0;
        b->reset = 0;
    }
}

void func_001BE430(void) {
    func_00121230(D_001ED8E8->bufs);
}

int func_001BE440(HdrQ *in) {
    int i;
    for (i = 0; i < 2; i++) {
        Elem *e = &D_001ED8E8->bufs[i].elems[D_001ED8E8->count];
        float *c = (float *)in;
        e->hdr.q = *in;
        e->ic[0] = F(255.0f * c[0]);
        e->ic[1] = F(255.0f * c[1]);
        e->ic[2] = F(255.0f * c[2]);
        e->ic[3] = F(255.0f * c[3]);
        e->head_idx = 0;
        e->tail_idx = 1;
        e->count = 0;
        e->total_time = 0.0f;
        e->last_frame = 0;
    }
    D_001ED8E8->count++;
    return D_001ED8E8->count - 1;
}

static void func_001BE550(Elem *e, char *m, float dt) {
    e->total_time += dt;
    if (e->count != 0) {
        do {
            if (e->total_time < e->hdr.f.max_time && e->count != 20) {
                break;
            }
            e->total_time -= e->hist[e->tail_idx].dt;
            e->tail_idx++;
            if (e->tail_idx == 20) {
                e->tail_idx = 0;
            }
            e->count--;
        } while (e->count != 0);
    }
    e->head_idx++;
    if (e->head_idx == 20) {
        e->head_idx = 0;
    }
    e->count++;
    vmat4_load((float *)(m + 0x180));
    vmat4_apply((float *)&e->hist[e->head_idx].pos, e->hdr.f.pos);
    e->hist[e->head_idx].dt = dt;
}

void func_001BE660(char *m, int dt_int) {
    SubBuf *cur;
    int prev_frame;
    int rst;
    float dt;
    Elem *e;

    dt = 0.00083333335f * (float)dt_int;
    cur = D_001ED8E8->cur;
    cur->frame++;
    rst = cur->reset;
    cur->reset = 0;
    if (D_001ED8E8->count != 0) {
        prev_frame = cur->frame - 1;
        e = cur->head;
        while (1) {
            if (e == 0) {
                break;
            }
            if (e->last_frame != prev_frame || rst != 0) {
                e->head_idx = 0;
                e->tail_idx = 1;
                e->count = 0;
                e->total_time = 0.0f;
                e->last_frame = 0;
            }
            e->last_frame = cur->frame;
            func_001BE550(e, m, dt);
            e = e->next;
        }
    }
}
