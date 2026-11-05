typedef struct {
    unsigned short a;
    unsigned short b;
} Range;

extern unsigned short D_001ED970[12];
extern Range D_001ED958[3];

unsigned short func_001C4D10(unsigned char c)
{
    unsigned char idx = 0;
    unsigned char k = 0;
    int s;
    union {
        unsigned short s;
        char c[4];
    } u;
    char *q;
    char t;

    if (c >= 0x20 && c < 0x30) {
        k = 1;
    } else if (c >= 0x30 && c < 0x3A) {
        idx = 0;
    } else if (c >= 0x3A && c < 0x41) {
        k = 0xB;
    } else if (c >= 0x41 && c < 0x5B) {
        idx = 1;
    } else if (c >= 0x5B && c < 0x61) {
        k = 0x25;
    } else if (c >= 0x61 && c < 0x7B) {
        idx = 2;
    } else if (c >= 0x7B && c < 0x7F) {
        k = 0x3F;
    } else {
        return 0;
    }
    s = k ? D_001ED970[(c - 0x20) - (k - 1)] : c + D_001ED958[idx].a - D_001ED958[idx].b;
    u.s = s;
    q = &u.c[1];
    t = u.c[0];
    u.c[0] = *q;
    *q = t;
    return u.s;
}
