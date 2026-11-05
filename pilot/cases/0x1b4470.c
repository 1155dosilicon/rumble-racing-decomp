extern int g; void fn(float *a, float *b) { if (g > 1) { *b = *a + 0.25f * (*b - *a); } }
