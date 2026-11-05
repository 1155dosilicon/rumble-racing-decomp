typedef struct { char p[0x48]; char *x48; char q[4]; } E; extern E *D_001EEED0; extern int func_001D6510(char *, E *);
typedef struct { char p[0x80]; float a, b, c, d; char q[0x20]; } Q; extern Q D_001EEC00; extern void func_001D2910(int, Q *, int);
extern char D_001EDC38[0x100], D_001EDC14[0x100], D_001EDC3C[0x100], D_001EDC18[0x100], D_001EDC54[0x100], D_001EDC58[0x100];
void func_001D37E0(char *p) {
  int r; E *q = &D_001EEED0[17];
  q->x48 = p + 0xC89;
  r = func_001D6510(p + 0xC14, q);
  D_001EEC00.a = *(float *)(D_001EDC38 + ((unsigned char)p[0xC46] << 8)) + *(float *)(D_001EDC14 + ((unsigned char)p[0xC46] << 8));
  D_001EEC00.b = *(float *)(D_001EDC3C + ((unsigned char)p[0xC46] << 8)) + *(float *)(D_001EDC18 + ((unsigned char)p[0xC46] << 8));
  D_001EEC00.c = *(float *)(D_001EDC54 + ((unsigned char)p[0xC46] << 8)) + *(float *)(D_001EDC14 + ((unsigned char)p[0xC46] << 8));
  D_001EEC00.d = *(float *)(D_001EDC58 + ((unsigned char)p[0xC46] << 8)) + *(float *)(D_001EDC18 + ((unsigned char)p[0xC46] << 8));
  func_001D2910(r, &D_001EEC00, 1);
}
