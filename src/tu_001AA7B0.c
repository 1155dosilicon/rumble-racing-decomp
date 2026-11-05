typedef struct { char p[0x88]; int live; int a; float k90; float k94; float k98; float k9c; } T;
typedef struct { char pad[0x6C]; float k6c, k70, k74; int flags; int pad2; } E;
unsigned int func_00127ED0(void);
inline float R(void) { unsigned int r = func_00127ED0(); float f; asm { sll r, r, 9; srl r, r, 9; lui t0, 0x3F80; or r, r, t0; mtc1 r, f; mtc1 t0, f4; nop; sub.s f, f, f4; } return f; }
void func_001AA7B0(T *t, E *e, float dt)
{
    float v;
    if (!(e->flags & 1)) {
        e->k6c -= t->k9c * dt;
        if (e->k6c <= 0.0f) {
            e->flags |= 1;
            t->live--;
        }
        if (!(e->k70 <= 0.2f)) {
            e->k70 -= t->k98 * dt;
            if (e->k70 <= 0.2f) e->k70 = 0.2f;
        }
        e->k74 -= dt;
        if (e->k74 <= 0.0f) {
            v = t->k90 / 2.0f;
            e->k74 = v + v * R();
            e->k70 = 0.5f + 0.5f * R();
        }
    }
}
