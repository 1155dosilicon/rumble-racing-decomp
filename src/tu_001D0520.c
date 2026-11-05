void func_001D0520(char *s, int n) {
  int div = 1000000, lead = 1, d;
  for (; div > 0; div /= 10) {
    d = n / div;
    if (lead && d == 0 && div != 1) { s++; } else { *s = d + '0'; s++; lead = 0; }
    n -= d * div;
  }
}
