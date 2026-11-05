extern float D_001EEF00, D_001EEF04, D_001EEF08, D_001EEF20, D_001EEF24, D_001EEF28;
void func_001D4440(char *p) {
  float v = *(float *)(p + 0x48); float h = 0.5f; float t, r;
  v = v / h;
  asm { cvt.w.s t, v; cvt.s.w t, t; } t = v - t;
  if (t < h) { r = 0.4f + 0.6f * t; } else { r = 0.4f + 0.6f * (1.0f - t); }
  D_001EEF00 = D_001EEF08 = r; D_001EEF04 = 1.0f;
  v = *(float *)(p + 0x48); h = 0.4f; v = v / h;
  asm { cvt.w.s t, v; cvt.s.w t, t; } t = v - t;
  if (t < 0.5f) { r = h + 0.6f * t; } else { r = h + 0.6f * (1.0f - t); }
  D_001EEF24 = D_001EEF28 = r; D_001EEF20 = 1.0f;
}
