/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

extern char s_0815b058[], s_0815b064[], s_0815b074[], s_0815b080[], s_0815b088[];

int SAIPDbgData_GetRequest(struct GCFStruct *gcf, int *mode, struct GCFListFV **options, int *data)
{
    int ret = 1;
    const char *modeStr = 0;
    const char *dataStr = 0;

    if (gcf == 0)
        ret = 4;
    else if (mode == 0)
        ret = 4;
    else if (options == 0)
        ret = 4;
    else if (data == 0)
        ret = 4;
    else if (GCFStruct_GetIdentifier(gcf, s_0815b058,
                                     &modeStr) != 0 || modeStr == 0 || GCFStruct_GetNextFV4Name(gcf->values,
                                                                                                s_0815b064, options) != 0 || GCFStruct_GetIdentifier(gcf, s_0815b074, &dataStr) != 0 || SAIPDbgData_ParseMode(modeStr, mode) != 1)
        ret = 3;
    else if (StarRec_PAL_strcmp(s_0815b080, dataStr) == 0)
        *data = 1;
    else if (StarRec_PAL_strcmp(s_0815b088, dataStr) == 0)
        *data = 0;
    else
        ret = 3;
    return ret;
}
