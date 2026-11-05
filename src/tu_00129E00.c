typedef struct { unsigned short n:15; unsigned short e:1; } T; 
typedef struct { char p[0x186a8]; T *tag; char *dma; char q[0x18ab8-0x186b0]; unsigned long long *start, *cur; char r[0x18aec-0x18ac0]; int cnt; } P;
unsigned func_00129E00(P *p, int *out) {
  unsigned n;
  if (!p->cnt) return 0;
  if ((unsigned)p->cur & 0xF) *p->cur++ = 0;
  n = ((unsigned)p->cur - (unsigned)p->start) >> 4;
  *(int *)(p->dma + 0xc) = (n - 1) | 0x50000000;
  p->tag->n = p->cnt;
  *out = (int)p->start;
  return n;
}
