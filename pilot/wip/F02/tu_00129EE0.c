typedef struct { char p[0x18]; float w, h, d; } R; typedef struct { char p[0x74]; float a,b; char q[0x26]; unsigned char m; char r; float o; } E; typedef struct { char p[0x186b0]; R *t[256]; } P;
int func_00129EE0(P *p, E *e, char *s, int idx, char c, float *o1, float *o2, float *o3, float *o4) {
  float k = e->a * e->b; float sum = 0.0f; float w; R *r; char ch; int found = 0;
  s += idx;
  for (; (ch = *s) != 0; s++) { r = p->t[(unsigned char)ch]; if (r) { w = k * (e->m == 0 ? r->w : e->o); if (ch == c) { found = 1; break; } sum += w; idx++; } }
  if (!found) return -1;
  if (o1) *o1 = sum; if (o2) *o2 = w; if (o3) *o3 = r->h * k; if (o4) *o4 = r->d * k;
  return idx;
}
