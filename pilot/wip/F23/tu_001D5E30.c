typedef struct {
    char pad0[0x60];
    char items[20][0xE0];
    int x11E0;
    int x11E4;
    int x11E8;
    int x11EC;
    char sub[0x1830 - 0x11F0];
    float f1830;
    float f1834;
} S;

extern unsigned char func_001D5280(char *, void *, float);
extern void func_001D5AD0(void *, S *, char *, void *, unsigned char, float *, float *, float);
extern unsigned char func_001D5770(char *, float, float);
extern int func_001D4430(char *);
extern void func_001D5A50(char *);

int func_001D5E30(void *a0, S *s, void *a2, float f12) {
    unsigned char ret;
    unsigned char r1, r2;
    char *elem = s->items[s->x11E4];
    r1 = func_001D5280(s->sub, a2, f12);
    func_001D5AD0(a0, s, elem, a2, r1, &s->f1830, &s->f1834, f12);
    r2 = func_001D5770(s->sub, s->f1830, s->f1834);
    if (r2 == 2) {
        ret = 0;
    } else if (r2 == 1) {
        if (func_001D4430(s->items[0]) >= 2) {
            func_001D5A50(s->items[0]);
        }
        ret = 0;
    } else if (r2 == 0) {
        ret = 1;
    }
    return ret;
}
