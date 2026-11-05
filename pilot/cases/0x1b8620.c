typedef struct { char pad[0x1dd8a0]; float f; } S; void fn(S *p, int x) { p->f = 1.0f / (float)x; }
