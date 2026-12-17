/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
extern const char str_internal[] __asm__("s_08175fac");
extern const char str_ok[] __asm__("s_08175fc8");
extern const char str_param[] __asm__("s_08175fdc");
extern const char str_error[] __asm__("s_08176010");
extern const char str_notfound[] __asm__("s_0817602c");
extern const char str_set[] __asm__("s_0817604c");
extern const char str_reset[] __asm__("s_0817606c");
extern const char str_memory[] __asm__("s_08176090");
extern const char str_full[] __asm__("s_081760b0");

const char *AudioMatrix_GetErrorText(unsigned int err) __asm__("FUN_080f78c0");

const char *AudioMatrix_GetErrorText(unsigned int err)
{
    const char *s = str_internal;

    switch (err) {
    case 0:
        s = str_ok;
        break;
    case 1:
        s = str_param;
        break;
    case 2:
        s = str_error;
        break;
    case 3:
        s = str_notfound;
        break;
    case 4:
        s = str_set;
        break;
    case 5:
        s = str_reset;
        break;
    case 6:
        s = str_memory;
        break;
    case 7:
        s = str_full;
        break;
    }
    return s;
}
