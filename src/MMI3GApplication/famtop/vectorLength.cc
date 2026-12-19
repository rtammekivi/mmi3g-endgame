/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
double dsqrt(double v) __asm__("FUN_08048dcc");
double f092cfc54(const double *m) __asm__("FUN_092cfc54");
double f092cfc54(const double *m)
{
    return dsqrt(m[0] * m[0] + m[3] * m[3]);
}
double f092cfc7c(const double *m) __asm__("FUN_092cfc7c");
double f092cfc7c(const double *m)
{
    return dsqrt(m[1] * m[1] + m[4] * m[4]);
}
