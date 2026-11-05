typedef struct { float a,b,inv; } S; void fn(S *p) { p->inv = 1.0f / (p->b - p->a); }
