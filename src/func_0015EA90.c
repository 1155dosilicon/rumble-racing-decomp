typedef struct { char p[0x20]; float t; } S;
int func_0015EA90(S *s, float a, float b) { float d = a * b; if (d == 0.0f) { d = 0.01f; } if (s->t < d) { s->t = 0.0f; return 1; } s->t -= d; return 0; }
