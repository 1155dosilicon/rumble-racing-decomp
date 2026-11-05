typedef struct { char p[0x2b114]; __int128 **tail; int *cnt; char q[0x2b144-0x2b11c]; char *x144; } S;
typedef struct { int x0, x4; S *x8; } G; extern G *D_001E9AB4;
inline void tag(int a, int b, char *p) { asm { pextlw t0, a, b; pcpyld t0, zero, t0; lui t1, 0x3000; or t0, t0, t1; sq t0, 0(p) } }
inline void lnk(char *p, __int128 *d) { asm { pand t0, zero, zero; dsll32 t0, p, 0; lui t1, 0x2000; or t0, t0, t1; sq t0, 0(d) } }
void func_0012C290(int a, int b) { S *s = D_001E9AB4->x8; char *p = s->x144; __int128 *d; s->x144 = p + 0x20; tag(a, b, p); d = *s->tail; if (*s->cnt == 1) d++; *(__int128 *)(p + 0x10) = *d; lnk(p, d); *s->tail = (__int128 *)p; *s->cnt = 1; }
