/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saipmodule.h"

int SaipEvent_CreateParamFV(struct GCFListFV **fv, const char *id, const char *value)
{
    int ret = 1;

    if (fv == 0 || id == 0 || value == 0)
        ret = 4;
    else if (GCFStruct_InitListFV(fv, 0) != 0) {
        GCFStruct_FreeFV(*fv);
        ret = 3;
        *fv = 0;
    } else {
        (*fv)->type = 5;
        if (GCFStruct_AppendStringListFV(*fv, id) != 0) {
            GCFStruct_FreeFV(*fv);
            ret = 3;
            *fv = 0;
        } else if (GCFStruct_AppendStringListFV(*fv, value) != 0) {
            GCFStruct_FreeFV(*fv);
            ret = 3;
            *fv = 0;
        }
    }
    return ret;
}
