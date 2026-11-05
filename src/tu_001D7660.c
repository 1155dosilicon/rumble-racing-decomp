typedef struct Node {
    struct Node *next;
    int pad[3];
    int v[4];
    unsigned int flags;
    float f24;
    float f28;
    float f2C;
    unsigned int col;
    float f34;
    float f38;
    float f3C;
    char *p40;
} Node;

typedef struct {
    int v[4];
    unsigned int flags;
    float f14;
    float f18;
    float f1C;
    float r;
    float g;
    float b;
    float f2C;
    float f30;
    char *p34;
} Src;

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

extern Node *func_00120E60(int, int, int);
extern void func_00121230(void *);
extern DrawBuf *D_001F4A90;
extern Node *D_001F5B90;

inline int F(float f) { int r; asm { cvt.w.s f8, f; mfc1 r, f8; } return r; }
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
        it->c26 = 1;
        it->c25 = 2;
    }
}

Node *func_001D7660(Src *s) {
    int cg, cb, cr;
    Node *n = func_00120E60(0x50, 2, 0x40);
    if (!n) {
        return 0;
    }
    qcpy(n->v, s->v);
    n->flags = s->flags;
    n->p40 = s->p34;
    n->f24 = s->f14;
    n->f34 = s->f2C;
    n->f2C = s->f1C;
    cr = F(255.0f * s->r);
    cb = F(255.0f * s->b);
    cg = F(255.0f * s->g);
    n->col = cr | ((cb << 16) | (cg << 8));
    n->f38 = -n->f34 / s->f30;
    n->f3C = (s->f18 - s->f14) / s->f30;
    n->f28 = n->f24 + n->f2C;
    n->col = (n->col & 0xFFFFFF) | (F(255.0f * n->f34) << 24);
    n->next = 0;
    return n;
}

void func_001D7790(void *p) {
    func_00121230(p);
}

void func_001D77A0(Node *n, float dt) {
    n->f24 += n->f3C * dt;
    n->f28 = n->f24 + n->f2C;
    if (n->f28 < 0.0f) {
        n->f28 = 0.0f;
    }
    n->f34 += n->f38 * dt;
    if (n->f34 < 0.0f) {
        n->f34 = 0.0f;
        n->flags |= 0x80000000;
    } else {
        n->col = (n->col & 0xFFFFFF) | (F(255.0f * n->f34) << 24);
    }
}

void func_001D7850(Node *n) {
    int *src = n->p40 ? (int *)(n->p40 + 0x30) : n->v;
    if (n->flags & 1) {
        add_draw(src, 0, n->col, n->f28, n->f24);
    } else if (n->flags & 2) {
        add_draw(src, 0, n->col, n->f28, n->f24);
        add_draw(src, n->col, 0, n->f24, n->f24 - n->f2C);
    }
}

Node *func_001D79D0(Src *s) {
    Node *n = func_001D7660(s);
    if (!n) {
        return 0;
    }
    if (D_001F5B90) {
        n->next = D_001F5B90;
    }
    D_001F5B90 = n;
    return n;
}

void func_001D7A10(void) {
    Node *next;
    Node *prev = 0;
    Node *p = D_001F5B90;
    while (p) {
        next = p->next;
        if (p->flags & 0x80000000) {
            if (prev) {
                prev->next = next;
            } else {
                D_001F5B90 = next;
            }
            func_001D7790(p);
        } else {
            prev = p;
        }
        p = next;
    }
}

void func_001D7AA0(float dt) {
    Node *cur = D_001F5B90;
    while (cur) {
        func_001D77A0(cur, dt);
        cur = cur->next;
    }
    func_001D7A10();
}

void func_001D7B00(void) {
    Node *cur = D_001F5B90;
    while (cur) {
        func_001D7850(cur);
        cur = cur->next;
    }
}

void func_001D7B50(void) {
    Node *cur = D_001F5B90;
    while (cur) {
        Node *next = cur->next;
        func_001D7790(cur);
        cur = next;
    }
    D_001F5B90 = 0;
}

void func_001D7BA0(void) {
    D_001F5B90 = 0;
}

void func_001D7BB0(void) {
    func_001D7B50();
}
