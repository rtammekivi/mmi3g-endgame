extern long long hgFontExec(int a, int b, int c, int d, int e, int f, int g, int h, char *p, char *q, char *r) __asm__("FUN_00046420");

long long hgFontRunWith(int a, int b, int c, int d, int e, int f, int g, int h, char *p)
{
    char *r = p + 0x100;
    char *q = r;

    r += 0x200;
    return hgFontExec(a, b, c, d, e, f, g, h, p, q, r);
}

long long hgFontRunLocal(int a, int b, int c, int d, int e, int f, int g, int h)
{
    char buf[0x480];

    return hgFontRunWith(a, b, c, d, e, f, g, h, buf);
}
