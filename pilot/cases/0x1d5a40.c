typedef struct { char pad[0x18]; float x,y,z; } S; void fn(S *p, float x, float y, float z) { p->x = x; p->y = y; p->z = z; }
