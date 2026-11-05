typedef struct { float f[8]; } A; typedef struct { char p[0x14]; float g[7]; int h[4]; char q[0x11c]; int z[3]; } B;
void func_00137400(B *a, A *b) { a->g[0]=b->f[7]; a->g[1]=b->f[0]; a->g[2]=b->f[1]; a->g[3]=b->f[2]; a->g[4]=b->f[3]; a->g[5]=b->f[4]; a->g[6]=b->f[5]; a->h[0]=0; a->h[1]=0; a->h[2]=0; a->h[3]=0; a->z[0]=0; a->z[1]=0; a->z[2]=0; }
