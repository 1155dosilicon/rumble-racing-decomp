typedef struct {
    unsigned int last;
    int idx;
    int hist[16];
    unsigned int sum;
    unsigned int fps;
} Fps;

extern Fps D_001F4AD0;

inline unsigned int get_count(void) {
    unsigned int r;
    asm {
        mfc0 r, $9
    }
    return r;
}

void func_001BE2A0(void) {
    D_001F4AD0.last = get_count();
}

void func_001BE2B0(void) {
    unsigned int diff;
    int s;
    unsigned int c = get_count();
    Fps *f = &D_001F4AD0;

    if (f->last < c) {
        diff = c - f->last;
    } else {
        diff = ~(f->last - c) + 1;
    }
    s = f->sum;
    s += diff - f->hist[f->idx];
    f->sum = s;
    f->hist[f->idx] = diff;
    f->idx = (f->idx + 1) & 0xF;
    f->fps = D_001F4AD0.sum / 0xC0313;
}

void func_001BE350(void) {
    int i;
    for (i = 0; i < 16; i++) {
        D_001F4AD0.hist[i] = 0x25899C;
    }
    D_001F4AD0.sum = D_001F4AD0.hist[0] << 4;
    D_001F4AD0.idx = 0;
    D_001F4AD0.fps = 50;
}
