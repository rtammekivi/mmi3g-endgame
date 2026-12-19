/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -fomit-frame-pointer */
int convA(float v) __asm__("FUN_0804bc10");
int convB(float v) __asm__("FUN_0804b3a4");
int convC(double v) __asm__("FUN_0804be40");
int convD(double v) __asm__("FUN_0804bf90");
int f09248904(const char *p, int off) __asm__("FUN_09248904");
int f09248904(const char *p, int off)
{
    return convA(*(const float *)(p + off));
}
int f0925548c(const char *p, int off) __asm__("FUN_0925548c");
int f0925548c(const char *p, int off)
{
    return convB(*(const float *)(p + off));
}
int f092489d8(const unsigned char *p, int i, const float *tab) __asm__("FUN_092489d8");
int f092489d8(const unsigned char *p, int i, const float *tab)
{
    return convA(tab[p[i]]);
}
int f09255560(const unsigned char *p, int i, const float *tab) __asm__("FUN_09255560");
int f09255560(const unsigned char *p, int i, const float *tab)
{
    return convB(tab[p[i]]);
}
int f09248ab8(const char *p, int i, const float *tab) __asm__("FUN_09248ab8");
int f09248ab8(const char *p, int i, const float *tab)
{
    return convA(tab[*(const unsigned short *)(p + i)]);
}
int f09255640(const char *p, int i, const float *tab) __asm__("FUN_09255640");
int f09255640(const char *p, int i, const float *tab)
{
    return convB(tab[*(const unsigned short *)(p + i)]);
}
int f0924891c(const char *p, int off) __asm__("FUN_0924891c");
int f0924891c(const char *p, int off)
{
    return convC(*(const double *)(p + off));
}
int f092554a4(const char *p, int off) __asm__("FUN_092554a4");
int f092554a4(const char *p, int off)
{
    return convD(*(const double *)(p + off));
}
int f092489f4(const unsigned char *p, int i, const double *tab) __asm__("FUN_092489f4");
int f092489f4(const unsigned char *p, int i, const double *tab)
{
    return convC(tab[p[i]]);
}
int f0925557c(const unsigned char *p, int i, const double *tab) __asm__("FUN_0925557c");
int f0925557c(const unsigned char *p, int i, const double *tab)
{
    return convD(tab[p[i]]);
}
int f09248ad4(const char *p, int i, const double *tab) __asm__("FUN_09248ad4");
int f09248ad4(const char *p, int i, const double *tab)
{
    return convC(tab[*(const unsigned short *)(p + i)]);
}
int f0925565c(const char *p, int i, const double *tab) __asm__("FUN_0925565c");
int f0925565c(const char *p, int i, const double *tab)
{
    return convD(tab[*(const unsigned short *)(p + i)]);
}
