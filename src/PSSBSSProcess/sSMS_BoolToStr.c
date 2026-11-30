/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
extern const char sms_str0[] __asm__("d_082a6550");

int sSMS_BoolToStr(unsigned int v, const char **out) __asm__("FUN_08090f94");

int sSMS_BoolToStr(unsigned int v, const char **out)
{
    int ret = 1;

    switch (v) {
    case 0:
        *out = sms_str0;
        break;
    case 1:
        *out = sms_str0 + 4;
        break;
    case 2:
        *out = 0;
        break;
    default:
        ret = 5;
        break;
    }
    return ret;
}
