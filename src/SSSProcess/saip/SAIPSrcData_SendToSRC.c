/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b0ac[];

int SAIPSrcData_SendToSRC(struct SAIPSrcData *src, short *data, int cnt, int *flag, void *dbg)
{
    int ret = 1;

    if (src == 0)
        ret = 5;
    else if (flag == 0)
        ret = 4;
    else if (dbg == 0)
        ret = 4;
    else {
        if (StarRec_CC_InputData(src->cc, data, flag) != 0)
            ret = 9;
        SAIPDbgData_Dump(dbg, 1, cnt * 2, data, s_0815b0ac, src->f20);
    }
    return ret;
}
