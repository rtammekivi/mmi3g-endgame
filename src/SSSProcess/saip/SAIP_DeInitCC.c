/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_08157eb8[];

int SAIP_DeInitCC(struct Saip *saip)
{
    int ret = 1;
    const char *msg = 0;

    if (saip == 0)
        ret = 5;
    else if (saip->cc != 0) {
        StarRec_CC_FinalErrorString(saip->cc, &msg);
        SAIPDbgData_Dump(saip->dbgData, 4, StarRec_PAL_strlen(msg), msg, s_08157eb8, 0);
        if (StarRec_CC_Deinit(saip->cc) != 0)
            ret = 6;
        saip->cc = 0;
    }
    return ret;
}
