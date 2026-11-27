/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int TTYdev_WriteErrorToValue(const char *s) __asm__("FUN_0815fecc");

extern const char str_none[] __asm__("s_08351710");
extern const char str_timeout[] __asm__("s_08351724");
extern const char str_default[] __asm__("s_08351738");

int TTYdev_WriteErrorToValue(const char *s)
{
    if (StarRec_PAL_strcmp(s, str_none) == 0)
        return 0;
    if (StarRec_PAL_strcmp(s, str_timeout) == 0)
        return 1;
    if (StarRec_PAL_strcmp(s, str_default) == 0)
        return 2;
    return 3;
}
