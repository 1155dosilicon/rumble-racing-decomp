typedef struct {
    char pad[0x14];
    int size;
    unsigned char flag18;
    char pad2[0x40 - 0x19];
    char data[1];
} StreamItem;

typedef struct {
    StreamItem *items[0x400];
    int head;
    int tail;
    int count;
} Ring;

typedef struct {
    char buf1[0xE0000];
    char buf2[0xFC800];
    Ring ring;
    int pad_1DD80C;
    char mpeg[0x48];
    StreamItem *cur_item;
    char sub[0x10];
    int slot_idx;
    unsigned char active;
    unsigned char ended;
    unsigned char eof;
    char pad1;
    int tex_id;
    int x1DD878;
    int x1DD87C;
    int log2_w;
    int log2_h;
    int width;
    int height;
    float u_scale;
    float v_scale;
    long x1DD898;
    float frame_time;
    int frame_count;
    unsigned char has_tex;
} VideoPlayer;

extern int D_001F0260[4];

extern void func_00124A00(void);
extern void func_001AB720(void);
extern void func_00125070(void *);
extern void func_00125090(void *);
extern void func_00107168(void);
extern void func_00107458(void *, void *, int);
extern int func_0012A9F0(void *, int);
extern void func_001A7F90(void *, void *, int, int, int, unsigned char);

inline int C(int x) {
    int r;
    asm {
        .set noreorder
        plzcw r, x
        .set reorder
    }
    return r;
}

inline int L(int x) {
    int n = 30 - C(x);
    if (x == 1 << n) return n;
    return n + 1;
}

inline int alloc_tex(int size) {
    return func_0012A9F0(D_001F0260, size);
}

static int func_001B7B70(VideoPlayer *s) {
    func_00124A00();
    return s->ring.count;
}

void func_001B7BA0(VideoPlayer *s) {
    while (func_001B7B70(s) < 0x40) {
        func_001AB720();
    }
}

void func_001B7BF0(void *p) {
    func_00125070(p);
}

void func_001B7C00(void *p) {
    func_00125090(p);
}

void func_001B7C10(Ring *r) {
    int i;
    r->head = 0;
    r->tail = 0;
    r->count = 0;
    for (i = 0; i < 0x400; i++) {
        r->items[i] = 0;
    }
}

int func_001B7C50(Ring *r, StreamItem *item) {
    int idx = r->head++;
    if (r->head == 0x400) {
        r->head = 0;
    }
    r->count++;
    r->items[idx] = item;
    func_001B7BF0(item);
    return idx;
}

StreamItem *func_001B7CB0(Ring *r) {
    StreamItem *item;
    if (r->count == 0) {
        item = 0;
    } else {
        item = r->items[r->tail];
        r->tail++;
        if (r->tail == 0x400) {
            r->tail = 0;
        }
        r->count--;
    }
    return item;
}

int func_001B7D10(void *a0, void *a1, VideoPlayer *s) {
    StreamItem *it;
    if (s->cur_item != 0) {
        func_001B7C00(s->cur_item);
        s->cur_item = 0;
    }
    it = func_001B7CB0(&s->ring);
    s->cur_item = it;
    if (it == 0) {
        func_00107168();
        s->eof = 1;
        return 0;
    } else if (it->flag18 == 0) {
        func_00107458(a0, it->data, it->size - 0x10);
        return 1;
    } else {
        func_00107458(a0, it->data, it->size);
        return 1;
    }
}

void func_001B7DE0(VideoPlayer *s, int w, int h) {
    s->has_tex = 1;
    s->width = w;
    s->height = h;
    s->log2_w = L(s->width);
    s->log2_h = L(s->height);
    s->x1DD87C = ((1 << s->log2_w) + 0x3F) / 64;
    s->u_scale = (float)s->width / (float)(1 << s->log2_w);
    s->v_scale = (float)s->height / (float)(1 << s->log2_h);
    s->tex_id = alloc_tex(((1 << s->log2_w) * (1 << s->log2_h) * 4) / 256);
    func_001A7F90(s->sub, s, s->tex_id, s->width, s->height, 0);
}
