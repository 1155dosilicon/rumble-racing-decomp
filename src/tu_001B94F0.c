typedef struct Sub {
    int x0;
    unsigned int flags;
    char pad[0x38];
    void *p40;
    char pad2[0x40];
    int x84;
} Sub;

typedef struct Obj6C {
    int pad[3];
    char *pC;
} Obj6C;

typedef struct Node {
    struct Node *next;
    unsigned int flags;
    int pad[14];
    float v40[4];
    float f50;
    unsigned int x54;
    unsigned int x58;
    float f5C;
    float f60;
    int x64;
    int x68;
    Obj6C *p6C;
    Sub *p70;
    Sub *p74;
    Sub *p78;
} Node;

typedef struct {
    int v[4];
    unsigned int x10;
    unsigned int col14;
    float f18;
    float f1C;
    int x20;
    char c24;
    char c25;
    char c26;
    char c27;
    int pad[2];
} DrawItem;

typedef struct {
    DrawItem items[0xA0];
    int count;
} DrawBuf;

extern void func_00121230(void *);
extern unsigned int func_00127ED0(void);
extern void func_001AA670(Sub *, void *, void *);
extern float *D_001F2044;
extern float D_001E9700[4];
extern DrawBuf *D_001F4A90;
extern Node *D_001F4AC4;

inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
inline float R(void) { unsigned int r = func_00127ED0(); float f; asm { sll r, r, 9; srl r, r, 9; lui t0, 0x3F80; or r, r, t0; mtc1 r, f; mtc1 t0, f4; nop; sub.s f, f, f4; } return f; }
inline void vsub(float *r, float *y, float *x) { asm { lqc2 vf9, 0(x); lqc2 vf10, 0(y); vsub.xyzw vf10, vf9, vf10; sqc2 vf10, 0(r); } }
inline float my_sqrt(float x) { float r; asm { .set noreorder; sqrt.s r, x; .set reorder } return r; }
inline void qcpy(int *d, int *s) { asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder } }

inline void add_draw(int *src, unsigned int x10, unsigned int col14, float f18, float f1C) {
    if (D_001F4A90->count < 0xA0) {
        DrawItem *it = &D_001F4A90->items[D_001F4A90->count++];
        it->x10 = x10;
        it->col14 = col14;
        qcpy(it->v, src);
        it->f18 = f18;
        it->f1C = f1C;
        it->x20 = 0;
        it->c24 = 0;
        it->c26 = 0;
        it->c25 = 2;
    }
}

void func_001B94F0(Node *n) {
    if (n->p78) {
        n->p78->flags |= 0x80000000;
    }
    if (n->p70) {
        n->p70->flags |= 0x80000000;
    }
    if (n->p74) {
        n->p74->flags |= 0x80000000;
    }
    func_00121230(n);
}

void func_001B9550(Node *n, float dt) {
    float pos[4];
    float diff[4];
    if (n->p70) {
        n->f5C -= dt;
        if (n->f5C <= 0.0f) {
            float a1 = 6.2831855f * R();
            float a2 = 3.1415927f * R() - 1.5707964f;
            float *tab = D_001F2044;
            int i1 = F(2607.5945f * a1);
            float s1 = tab[i1 & 0x3FFF];
            float c1 = tab[(i1 + 0x1000) & 0x3FFF];
            int i2 = F(2607.5945f * a2);
            float s2 = tab[i2 & 0x3FFF];
            float c2 = tab[(i2 + 0x1000) & 0x3FFF];
            pos[0] = n->f50 * (c1 * c2);
            pos[1] = n->f50 * (s1 * c2);
            pos[2] = s2 * n->f50;
            pos[3] = 1.0f;
            func_001AA670(n->p70, D_001E9700, pos);
            n->f5C = 0.25f / (float)n->p70->x84;
        }
    }
    if (n->p6C) {
        vsub(diff, n->v40, (float *)(n->p6C->pC + 0xD0));
        if (my_sqrt(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2] + diff[3] * diff[3]) < 1.5625f) {
            n->p74->p40 = n->p6C->pC + 0xA0;
        } else {
            n->p74->p40 = 0;
        }
    }
    if (n->p74 && n->p74->p40) {
        n->f60 -= dt;
        if (n->f60 <= 0.0f) {
            func_001AA670(n->p74, D_001E9700, D_001E9700);
            n->f60 = (0.25f / (float)n->p74->x84) * (1.0f + 4.0f * R());
        }
    }
}

void func_001B9840(Node *n) {
    add_draw((int *)n->v40, n->x54, n->x58, 0.0f, n->f50);
    add_draw((int *)n->v40, n->x58, n->x54, n->f50, 0.015625f + n->f50);
}

void func_001B9930(void) {
    Node *next;
    Node *prev = 0;
    Node *p = D_001F4AC4;
    while (p) {
        next = p->next;
        if (p->flags & 0x80000000) {
            if (prev) {
                prev->next = next;
            } else {
                D_001F4AC4 = next;
            }
            func_001B94F0(p);
        } else {
            prev = p;
        }
        p = next;
    }
}

void func_001B99C0(float dt) {
    Node *cur = D_001F4AC4;
    while (cur) {
        func_001B9550(cur, dt);
        cur = cur->next;
    }
    func_001B9930();
}

void func_001B9A20(void) {
    Node *cur = D_001F4AC4;
    while (cur) {
        func_001B9840(cur);
        cur = cur->next;
    }
}

void func_001B9A70(void) {
    Node *cur = D_001F4AC4;
    while (cur) {
        Node *next = cur->next;
        func_001B94F0(cur);
        cur = next;
    }
    D_001F4AC4 = 0;
}

void func_001B9AC0(void) {
    D_001F4AC4 = 0;
}

void func_001B9AD0(void) {
    func_001B9A70();
}
