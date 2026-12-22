/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815af90[], s_0815afa0[], s_0815afb4[], s_0815afc8[], s_0815afe0[], s_0815aff0[], s_0815b008[],
    s_0815b024[], s_0815b034[];

int SAIPDbgData_ParseMode(const char *name, int *mode)
{
    int ret = 1;

    if (name == 0 || mode == 0)
        ret = 4;
    else if (StarRec_PAL_strcmp(name, s_0815af90) == 0)
        *mode = 8;
    else if (StarRec_PAL_strcmp(name, s_0815afa0) == 0)
        *mode = 1;
    else if (StarRec_PAL_strcmp(name, s_0815afb4) == 0)
        *mode = 2;
    else if (StarRec_PAL_strcmp(name, s_0815afc8) == 0)
        *mode = 0;
    else if (StarRec_PAL_strcmp(name, s_0815afe0) == 0)
        *mode = 5;
    else if (StarRec_PAL_strcmp(name, s_0815aff0) == 0)
        *mode = 6;
    else if (StarRec_PAL_strcmp(name, s_0815b008) == 0)
        *mode = 7;
    else if (StarRec_PAL_strcmp(name, s_0815b024) == 0)
        *mode = 3;
    else if (StarRec_PAL_strcmp(name, s_0815b034) == 0)
        *mode = 4;
    else {
        *mode = 8;
        ret = 4;
    }
    return ret;
}
