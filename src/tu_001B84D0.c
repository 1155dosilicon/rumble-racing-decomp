typedef struct {
    char pad[0x0C];
    int idx0C;
    int x10;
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
    int w;
    int h;
    int frame_cnt;
    char rest[0x48 - 0x0C];
} Mpeg;

typedef struct {
    char buf1[0xE0000];
    char buf2[0xFC800];
    Ring ring;
    int pad_1DD80C;
    Mpeg mpeg;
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

extern VideoPlayer **D_001ED11C;
extern int D_001F0260[4];

extern void func_00107168(void);
extern VideoPlayer *func_00120E60(int, int, int);
extern void func_00107210(Mpeg *, void *, int);
extern int func_001B7D10(void *, void *, VideoPlayer *);
extern void func_00107670(Mpeg *, int, int (*)(void *, void *, VideoPlayer *), VideoPlayer *);
extern void func_001A7B60(void *);
extern void func_001A7B70(void *);
void func_001B8620(VideoPlayer *, int);
VideoPlayer *func_001B86E0(int, VideoPlayer *);
extern void func_0012AAF0(void *, int);
extern void func_001A7BC0(void *);
extern void func_00107450(Mpeg *);
extern void func_00121230(void *);
extern int func_001B7C50(Ring *, StreamItem *);
extern void func_001B7C00(void *);
extern StreamItem *func_001B7CB0(Ring *);
extern void func_001B7C10(Ring *);
extern void func_001075C8(Mpeg *);
extern long func_00163E60(int);
extern void func_001B7BA0(VideoPlayer *);
extern int func_001075A8(Mpeg *);
extern int func_00107490(Mpeg *, VideoPlayer *, int);
extern void func_001AB5F0(void);
extern void func_001B7DE0(VideoPlayer *, int, int);
extern void func_001A7EB0(void *);
extern void func_001A7F60(void *);
extern void func_00122810(void);
extern void func_001000C0(int, int, int, int);
extern void func_00100248(void *, int, int, int, int, int);
extern void func_001004B8(void *);

inline VideoPlayer *get_player(int idx) {
    return D_001ED11C[idx];
}

inline float elapsed(long t0) {
    return 3.390842e-09f * (float)(int)(func_00163E60(0) - t0);
}

inline unsigned char is_empty(Ring *r) {
    return (r->count == 0) ? 1 : 0;
}

inline int check_frame_time(VideoPlayer *s) {
    if (elapsed(s->x1DD898) < s->frame_time) {
        return 0;
    }
    return 1;
}

void func_001B84D0(void) {
    int i;
    func_00107168();
    for (i = 0; i < 8; i++) {
        D_001ED11C[i] = 0;
    }
}

void func_001B8520(void) {
}

VideoPlayer *func_001B8530(void) {
    VideoPlayer *s = func_00120E60(sizeof(VideoPlayer), 2, 0x40);
    func_00107210(&s->mpeg, s->buf2, 0xFC800);
    func_00107670(&s->mpeg, 1, func_001B7D10, s);
    func_001A7B60(s->sub);
    func_001A7B70(s->sub);
    s->slot_idx = -1;
    s->tex_id = -1;
    s->x1DD878 = 0;
    s->active = 0;
    s->has_tex = 0;
    func_001B8620(s, 33);
    return s;
}

void func_001B8620(VideoPlayer *s, int fps) {
    s->frame_time = 1.0f / (float)fps;
}

void func_001B8650(VideoPlayer *s) {
    if (s->slot_idx != -1) {
        func_001B86E0(s->slot_idx, 0);
    }
    if (s->tex_id != -1) {
        func_0012AAF0(D_001F0260, s->tex_id);
    }
    func_001A7BC0(s->sub);
    func_00107450(&s->mpeg);
    func_00121230(s);
}

VideoPlayer *func_001B86E0(int idx, VideoPlayer *s) {
    VideoPlayer *old = D_001ED11C[idx];
    if (old != 0) {
        old->slot_idx = -1;
    }
    D_001ED11C[idx] = s;
    if (s != 0) {
        s->slot_idx = idx;
    }
    return old;
}

void func_001B8730(StreamItem *it) {
    VideoPlayer *s = D_001ED11C[it->idx0C];
    if (s != 0) {
        func_001B7C50(&s->ring, it);
    }
    func_001B7C00(it);
}

void func_001B8790(VideoPlayer *s) {
    if (s->active) {
        s->active = 0;
        *(volatile int *)0x1000B400 = 0;
        if (s->cur_item != 0) {
            func_001B7C00(s->cur_item);
            s->cur_item = 0;
        }
        while (!is_empty(&s->ring)) {
            func_001B7C00(func_001B7CB0(&s->ring));
        }
    }
}

void func_001B8840(VideoPlayer *s) {
    func_001B7C10(&s->ring);
    s->cur_item = 0;
    s->active = 1;
    s->frame_count = -1;
    s->ended = 0;
    s->eof = 0;
    func_001075C8(&s->mpeg);
    s->x1DD898 = func_00163E60(0);
    func_001B7BA0(s);
}

void func_001B88E0(void) {
    VideoPlayer *s;
    int i;
    for (i = 0; i < 8; i++) {
        s = D_001ED11C[i];
        if (s != 0 && s->active) {
            if (check_frame_time(s)) {
                s->x1DD898 = func_00163E60(0);
                if (s->eof || func_001075A8(&s->mpeg)) {
                s->ended = 1;
                func_001B8790(s);
            } else {
                if (func_00107490(&s->mpeg, s, 0x38000) >= 0) {
                    func_001AB5F0();
                    s->frame_count++;
                    if (s->mpeg.frame_cnt == 0 && s->tex_id == -1) {
                        func_001B7DE0(s, s->mpeg.w, s->mpeg.h);
                    }
                    func_001A7EB0(s->sub);
                    func_001A7F60(s->sub);
                }
            }
            }
        }
    }
}

void func_001B8AE0(void) {
    char env[48];
    func_00122810();
    func_001000C0(0, 1, 2, 0);
    func_00100248(env, 1, 0x200, 0x1C0, 0, 0);
    func_001004B8(env);
}

void func_001B8B40(void) {
    func_00122810();
    func_001000C0(0, 1, 2, 1);
    func_00122810();
}
