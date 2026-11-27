/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804816c");
int TTYdev_PhoneCtrlResultToValue(const char *s) __asm__("FUN_0815fcfc");

extern const char str_timeout[] __asm__("s_08351570");
extern const char str_ok[] __asm__("s_08351584");
extern const char str_error[] __asm__("s_08351594");
extern const char str_parameterError[] __asm__("s_083515a8");
extern const char str_aborted[] __asm__("s_083515c4");

int TTYdev_PhoneCtrlResultToValue(const char *s)
{
    if (StarRec_PAL_strcmp(s, str_timeout) == 0)
        return 0;
    if (StarRec_PAL_strcmp(s, str_ok) == 0)
        return 1;
    if (StarRec_PAL_strcmp(s, str_error) == 0)
        return 2;
    if (StarRec_PAL_strcmp(s, str_parameterError) == 0)
        return 3;
    if (StarRec_PAL_strcmp(s, str_aborted) == 0)
        return 4;
    return 5;
}
