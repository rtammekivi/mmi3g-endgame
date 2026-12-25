/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "response.h"

int SPMAddEmptyResult(struct GCFStruct *msg, unsigned status) __asm__("FUN_0807d830");

extern char s_0814997c[], s_0814998c[], s_08149910[];
extern char s_0814991c[], s_08149924[], s_08149930[], s_0814993c[], s_08149954[], s_08149970[];

int SPMAddEmptyResult(struct GCFStruct *msg, unsigned status)
{
    struct GCFFV *fv = 0;
    struct GCFFV *results = 0;
    int err;
    int ret;
    int set;

    if (msg == 0) {
        ret = 0;
    } else if (GCFStruct_InitFV(&results, s_0814997c) != 0) {
        ret = 0;
    } else {
        results->value.list = 0;
        results->type = 5;
        if (GCFStruct_AppendFV(msg, results) != 0) {
            ret = 0;
            GCFStruct_FreeFV(results);
            results = 0;
        } else {
            err = GCFStruct_InitFV(&fv, s_0814998c);
            if (err != 0) {
                ret = 0;
            } else {
                set = GCFStruct_SetFV_Value(fv, 3, 0);
                if (set != 0) {
                    GCFStruct_FreeFV(fv);
                    fv = 0;
                    ret = 0;
                } else if (GCFStruct_AppendFV(msg, fv) != 0) {
                    GCFStruct_FreeFV(fv);
                    fv = 0;
                    ret = 0;
                } else {
                    fv = 0;
                    ret = GCFStruct_InitFV(&fv, s_08149910) == 0;
                }
            }
        }
        if (ret == 1) {
            switch (status) {
            case 1:
                if (GCFStruct_SetFV_Value(fv, 1, s_0814991c) != 0)
                    ret = 0;
                break;
            case 2:
                if (GCFStruct_SetFV_Value(fv, 1, s_08149924) != 0)
                    ret = 0;
                break;
            case 3:
                if (GCFStruct_SetFV_Value(fv, 1, s_08149930) != 0)
                    ret = 0;
                break;
            case 4:
                if (GCFStruct_SetFV_Value(fv, 1, s_0814993c) != 0)
                    ret = 0;
                break;
            case 5:
                if (GCFStruct_SetFV_Value(fv, 1, s_08149954) != 0)
                    ret = 0;
                break;
            case 6:
                if (GCFStruct_SetFV_Value(fv, 1, s_08149970) != 0)
                    ret = 0;
                break;
            case 0:
                ret = 0;
                break;
            }
            if (ret == 1) {
                if (GCFStruct_AppendFV(msg, fv) != 0) {
                    GCFStruct_FreeFV(fv);
                    fv = 0;
                    ret = 0;
                }
            } else {
                GCFStruct_FreeFV(fv);
                fv = 0;
            }
        }
    }
    if (ret != 1) {
        if (fv != 0)
            GCFStruct_FreeFV(fv);
        if (results != 0)
            GCFStruct_FreeFV(results);
    }
    return ret;
}
