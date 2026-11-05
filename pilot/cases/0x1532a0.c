typedef struct { float v[4]; } __attribute__((aligned(16))) V; typedef struct { char pad[0x70]; V m[8]; } Q; typedef struct { char pad[0x70]; Q *q; } S;
void fn(S *p, int i, V *o) { V *s = &p->q->m[i]; *o = *s; }
