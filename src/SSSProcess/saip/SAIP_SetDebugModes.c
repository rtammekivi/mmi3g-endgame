/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815aa18[], s_0815aa54[], s_0815aa88[];

int SAIP_SetDebugModes(struct Saip *saip)
{
    int more = 1;
    int ret = 3;
    struct GCFStruct *gcf = 0;
    int mode = 8;

    if (saip != 0) {
        ret = SAIPDbgData_ModeListReset(saip->dbgData);
        while (ret == 1 && more) {
            ret = SAIPDbgData_ModeListGetNext(saip->dbgData, &gcf);
            if (ret != 1)
                SAIP_SendError(saip, s_0815aa18);
            else if (gcf == 0)
                more = 0;
            else {
                ret = SAIP_SetDebugMode(saip, gcf, &mode);
                if (ret != 1)
                    SAIP_SendError(saip, s_0815aa54);
                else if (mode == 8) {
                    if (SAIP_ResetDbgModes(saip) != 1)
                        SAIP_SendError(saip, s_0815aa88);
                }
            }
        }
    }
    return ret;
}
