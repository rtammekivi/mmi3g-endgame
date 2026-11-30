/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int MtagPlugin_SelectValue(const char *a, const char *b, const char *c, const char *d, const char *e,
                           char *buf, unsigned int size) __asm__("FUN_080a6464");
int StarRec_PAL_atoi32(const char *s) __asm__("FUN_08048a64");

int MtagPlugin_SelectInt(const char *a, const char *b, const char *c, const char *d, const char *e,
                         int *out) __asm__("FUN_080a6708");

int MtagPlugin_SelectInt(const char *a, const char *b, const char *c, const char *d, const char *e, int *out)
{
    int ret = 1;
    char buf[1024];

    if (a == 0)
        ret = 0;
    else if (b == 0)
        ret = 0;
    else if (c == 0)
        ret = 0;
    else if (d == 0)
        ret = 0;
    else if (out == 0)
        ret = 0;
    else if (MtagPlugin_SelectValue(a, b, c, d, e, buf, sizeof buf) != 1)
        ret = 0;
    else
        *out = StarRec_PAL_atoi32(buf);
    return ret;
}
