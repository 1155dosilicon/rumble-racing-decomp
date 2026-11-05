typedef struct {
    unsigned int data[5][8];
    int xA0;
    int xA4;
    int xA8;
    int xAC;
    int xB0;
    float fB4;
    float fB8;
    float fBC[2];
    char xC4;
    char pad[0x3B];
} SubItem;

typedef struct {
    float v0[4];
    float v10[4];
    char pad[0x1900];
    void *p1920;
    void *p1924;
    void *p1928;
    unsigned char x192C;
    char pad2[3];
    float f1930;
    float f1934;
    float f1938[3];
    float f1944;
    int x1948;
    int count194C;
    char pad3[0x30];
    SubItem items[2];
    unsigned char active1B80;
} Mgr;

typedef struct {
    char pad[0x140];
    float m140[16];
    char pad2[0x2A0];
    float f420;
    float f424;
    char pad3[0x28];
    float f450;
    float f454;
} Cam;

typedef struct {
    Cam *cam;
    char pad[0x1190];
    int idx1194;
} View;

typedef struct {
    int x0;
    View *view;
} Game;

extern Mgr *D_001ED120;
extern float D_001ED7F0[1][8];
extern Game *D_001EB0A8;
extern int D_001EF384;

extern void func_001BB2E0(void);

inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }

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

static float func_001BBCA0(SubItem *sub, float *out) {
    int z = F(out[2] / out[3]);
    int j, i;
    float sum = 0.0f;
    for (i = sub->xA8; i < sub->xA8 + sub->xB0; i++) {
        for (j = sub->xA4; j < sub->xA4 + sub->xAC; j++) {
            if ((sub->data[i][j] & 0xFFFFFF) < (unsigned int)(z + 0x10)) {
                sum += D_001ED7F0[i][j];
            }
        }
    }
    return sum * D_001ED120->f1944;
}

void func_001BD2E0(void) {
    if (D_001ED120->active1B80) {
        float out[4];
        View *v = D_001EB0A8->view;
        int idx = v->idx1194;
        Cam *cam = v->cam;
        SubItem *sub = &D_001ED120->items[idx];
        float inv_w;

        vmat4_load(cam->m140);
        vmat4_apply(out, D_001ED120->v0);
        inv_w = 1.0f / out[3];
        sub->fB4 = cam->f450 + (out[0] * inv_w - cam->f420);
        sub->fB8 = cam->f454 + (out[1] * inv_w - cam->f424);
        sub->fBC[1 - (D_001EF384 & 1)] = func_001BBCA0(sub, out);
        func_001BB2E0();
    }
}
