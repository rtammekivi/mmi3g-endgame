/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int TTYdev_ModemDisposToValue(const char *s) __asm__("FUN_0815fdac");

extern const char str_static[] __asm__("s_083515f8");
extern const char str_dynamic[] __asm__("s_0835160c");

int TTYdev_ModemDisposToValue(const char *s)
{
    if (StarRec_PAL_strcmp(s, str_static) == 0)
        return 0;
    if (StarRec_PAL_strcmp(s, str_dynamic) == 0)
        return 1;
    return 2;
}
