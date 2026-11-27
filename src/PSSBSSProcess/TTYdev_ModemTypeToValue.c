/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int TTYdev_ModemTypeToValue(const char *s) __asm__("FUN_0815fd6c");

extern const char str_bt[] __asm__("s_083515d8");
extern const char str_nad[] __asm__("s_083515e8");

int TTYdev_ModemTypeToValue(const char *s)
{
    if (StarRec_PAL_strcmp(s, str_bt) == 0)
        return 0;
    if (StarRec_PAL_strcmp(s, str_nad) == 0)
        return 1;
    return 2;
}
