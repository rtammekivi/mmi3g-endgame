/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
int StarRec_PAL_strcmp(const char *a, const char *b);

extern const char str_true[] __asm__("s_0811c0f4");
extern const char str_false[] __asm__("s_0811c0fc");

int ParseBool(const char *s) __asm__("FUN_0804f314");

int ParseBool(const char *s)
{
    int ret;

    if (StarRec_PAL_strcmp(str_true, s) == 0)
        ret = 1;
    else if (StarRec_PAL_strcmp(str_false, s) == 0)
        ret = 0;
    else
        ret = -1;
    return ret;
}
