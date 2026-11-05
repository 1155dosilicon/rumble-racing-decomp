typedef struct { char pad[0x160]; float t; } S; extern S *g; void fn(int x) { g->t += 0.0039999997f * (float)x; }
