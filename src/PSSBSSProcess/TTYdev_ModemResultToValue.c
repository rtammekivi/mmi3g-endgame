/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int TTYdev_ModemResultToValue(const char *s) __asm__("FUN_0815fdec");

extern const char str_timeout[] __asm__("s_08351624");
extern const char str_ok[] __asm__("s_0835163c");
extern const char str_notSupported[] __asm__("s_0835164c");
extern const char str_notAllowed[] __asm__("s_08351668");
extern const char str_parameterError[] __asm__("s_08351684");
extern const char str_systemError[] __asm__("s_083516a4");
extern const char str_notOpen[] __asm__("s_083516c0");

int TTYdev_ModemResultToValue(const char *s)
{
    if (StarRec_PAL_strcmp(s, str_timeout) == 0)
        return 0;
    if (StarRec_PAL_strcmp(s, str_ok) == 0)
        return 1;
    if (StarRec_PAL_strcmp(s, str_notSupported) == 0)
        return 2;
    if (StarRec_PAL_strcmp(s, str_notAllowed) == 0)
        return 3;
    if (StarRec_PAL_strcmp(s, str_parameterError) == 0)
        return 4;
    if (StarRec_PAL_strcmp(s, str_systemError) == 0)
        return 5;
    if (StarRec_PAL_strcmp(s, str_notOpen) == 0)
        return 6;
    return 7;
}
