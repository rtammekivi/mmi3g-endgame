#include "src_types.h"

extern int param_set(SRC *h, int param, int value) __asm__("FUN_00023f94");

int StarRec_SRC_Write_setParam(SRC *h, int param, int value)
{
    int rc = 0x18002;

    if (h != 0)
        rc = param_set(h, param, value);
    return rc;
}

int StarRec_SRC_Read_setParam(SRC *h, int param, int value)
{
    int rc = 0x18002;

    if (h != 0)
        rc = param_set(h, param, value);
    return rc;
}
