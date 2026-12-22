/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int GCFStruct_InitFV(void **fv, const char *name);
int GCFStruct_FreeFV(void *fv);
int GCFStruct_SetFV_Value(void *fv, int type, const char *value);
int GCFStruct_AppendFV(struct GCFStruct *gcf, void *fv);
int SPMConvert_AppendError(struct GCFStruct *gcf, unsigned status) __asm__("FUN_0807806c");

extern char s_081488a0[], s_081488ac[], s_081488b4[], s_081488c0[], s_081488cc[], s_081488e4[], s_08148900[];

int SPMConvert_AppendError(struct GCFStruct *gcf, unsigned status)
{
    void *fv = 0;
    int ret = 1;

    if (gcf == 0) {
        ret = 0;
    } else {
        if (GCFStruct_InitFV(&fv, s_081488a0) != 0) {
            ret = 0;
        } else {
            switch (status) {
            case 1:
                if (GCFStruct_SetFV_Value(fv, 1, s_081488ac) != 0)
                    ret = 0;
                break;
            case 2:
                if (GCFStruct_SetFV_Value(fv, 1, s_081488b4) != 0)
                    ret = 0;
                break;
            case 3:
                if (GCFStruct_SetFV_Value(fv, 1, s_081488c0) != 0)
                    ret = 0;
                break;
            case 4:
                if (GCFStruct_SetFV_Value(fv, 1, s_081488cc) != 0)
                    ret = 0;
                break;
            case 5:
                if (GCFStruct_SetFV_Value(fv, 1, s_081488e4) != 0)
                    ret = 0;
                break;
            case 6:
                if (GCFStruct_SetFV_Value(fv, 1, s_08148900) != 0)
                    ret = 0;
                break;
            case 0:
                ret = 0;
                break;
            default:
                ret = 0;
                break;
            }
        }
        if (ret == 1 && fv != 0)
            ret = GCFStruct_AppendFV(gcf, fv) == 0;
    }
    if (ret != 1 && fv != 0)
        GCFStruct_FreeFV(fv);
    return ret;
}
