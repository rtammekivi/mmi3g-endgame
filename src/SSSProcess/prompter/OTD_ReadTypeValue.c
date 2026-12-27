/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "otd.h"

int OTD_ReadTypeValue(void *bstr, int *type, int *value) __asm__("FUN_0805a150");

int OTD_ReadTypeValue(void *bstr, int *type, int *value)
{
    unsigned int val = 0;

    if (bstr == 0)
        return 0;
    if (type == 0)
        return 0;
    if (value == 0)
        return 0;
    if (StarRec_BStrReadInt32(bstr, (int *)&val) != 0)
        return 0;
    *type = (val >> 16) & 0xff;
    *value = val & 0xffff;
    if (value != type)
        *value = val & 0xffff;
    return 1;
}
