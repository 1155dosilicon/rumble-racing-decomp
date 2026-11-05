typedef struct {
    int v[4];
    unsigned int x10;
    unsigned int col14;
    float f18;
    float f1C;
    float f20;
    char c24;
    char c25;
    char c26;
    char c27;
    int pad[2];
} DrawItem;
typedef struct { DrawItem items[0xA0]; int count; } DrawBuf;
typedef struct { float x; int y, z; void *p; int w; } Sub;
typedef struct { char pad0[0x50]; int v50[4]; char pad1[0x98]; Sub sub; } S;
extern DrawBuf *D_001F4A90;
void func_001CD9F0(void *);
inline void qcpy(int *d, int *s) { asm { .set noreorder; lq t0, 0(s); sq t0, 0(d); .set reorder } }
inline void add_draw(int *src, unsigned int x10, unsigned int col14, float f18, float f1C) {
    if (D_001F4A90->count < 0xA0) {
        DrawItem *it = &D_001F4A90->items[D_001F4A90->count++];
        it->x10 = x10; it->col14 = col14; qcpy(it->v, src);
        it->f18 = f18; it->f1C = f1C; it->f20 = 0.0f;
        it->c24 = 0; it->c26 = 1; it->c25 = 2;
    }
}
inline void add_draw2(int *src, unsigned int x10, unsigned int col14, float f18) {
    if (D_001F4A90->count < 0xA0) {
        DrawItem *it = &D_001F4A90->items[D_001F4A90->count++];
        it->x10 = x10; it->col14 = col14; qcpy(it->v, src);
        it->f18 = f18; it->f1C = 0.0f; it->f20 = 1.57079637f;
        it->c24 = 0; it->c26 = 1; it->c25 = 4;
    }
}
inline float get_x(Sub *p) { return p->x; }
void func_00135B70(S *s) {
    add_draw(s->v50, 0, 0x60FFA8A8, 0.0f, get_x(&s->sub));
    add_draw(s->v50, 0, 0x60FFA8A8, get_x(&s->sub) + 0.100000001f * get_x(&s->sub), get_x(&s->sub));
    add_draw2(s->v50, 0, 0x80FFB8B8, 3.0f * get_x(&s->sub));
    if (s->sub.p != 0) func_001CD9F0(s->sub.p);
    s->sub.w = 1;
}
