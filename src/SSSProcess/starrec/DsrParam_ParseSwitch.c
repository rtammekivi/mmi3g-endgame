/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsr.h"

struct DsrSwitch DsrParam_ParseSwitch(const char *text) __asm__("FUN_080aa3c4");

extern char s_0815ea4c[], s_08179f50[], s_08179f54[];

struct DsrSwitch DsrParam_ParseSwitch(const char *text)
{
    struct DsrSwitch ret;

    ret.value = 2;
    ret.valid = 1;
    if (StarRec_PAL_strcmp(text, s_08179f54) == 0) {
        ret.value = 1;
        return ret;
    }
    if (StarRec_PAL_strcmp(text, s_08179f50) == 0) {
        ret.value = 0;
        return ret;
    }
    if (StarRec_PAL_strcmp(text, s_0815ea4c) == 0) {
        ret.value = 2;
        return ret;
    }
    ret.valid = 0;
    return ret;
}
