typedef struct { int a; float k; } It; typedef struct { char p[0xfa0]; It *t[1]; } L;
void func_0012E9C0(L *l, int lo, int hi) {
 if (lo < hi) { int i; int j = hi; It **t = l->t; It **pi = &t[lo], **pj = &t[hi]; float k = t[(lo + hi) >> 1]->k; i = lo;
  while (i <= j) { while (i < hi && (*pi)->k > k) { i++; pi++; }  while (lo < j && (*pj)->k < k) { j--; pj--; } if (i <= j) { It *x = *pi; *pi = *pj; *pj = x; i++; j--; pi++; pj--; } }
  if (lo < j) func_0012E9C0(l, lo, j); if (i < hi) func_0012E9C0(l, i, hi); } }
