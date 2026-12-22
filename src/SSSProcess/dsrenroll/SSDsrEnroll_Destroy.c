/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "enroll.h"

int StarRec_PAL_MutexDeInit(void **m);
int StarRec_PAL_SemaDeInit(void **s);
int SSDsr_Destroy(void **dsr) __asm__("FUN_080e6d44");
int SAIPSrc_Destroy(void **source) __asm__("FUN_0809ef04");

int SSDsrEnroll_Destroy(struct SSDsrEnroll **handle) __asm__("FUN_0806582c");

int SSDsrEnroll_Destroy(struct SSDsrEnroll **handle)
{
    int ret = 1;
    struct SSDsrEnroll *enroll;

    if (handle != 0 && *handle != 0) {
    enroll = *handle;
    SSDsr_Destroy(&enroll->dsr);
    StarRec_PAL_MutexWait(enroll->mutex);
    if (enroll->ignoredErrors != 0) {
        internStarRec_PAL_free(enroll->ignoredErrors);
        enroll->ignoredErrors = 0;
    }
    if (enroll->number >= 0) {
        StarRec_PAL_MutexSignal(enroll->mutex);
        if (enroll->source != 0 && enroll->extension != 0)
            SSDsrEnroll_StorePattern(enroll, enroll->number, enroll->rulename);
    } else {
        StarRec_PAL_MutexSignal(enroll->mutex);
    }
    if (enroll->sema != 0)
        StarRec_PAL_SemaDeInit(&enroll->sema);
    if (enroll->f64 != 0) {
        GCFStruct_FreeGCFStruct(enroll->f64);
        enroll->f64 = 0;
    }
    if (enroll->f68 != 0) {
        GCFStruct_FreeGCFStruct(enroll->f68);
        enroll->f68 = 0;
    }
    if (enroll->lastPattern != 0) {
        internStarRec_PAL_free(enroll->lastPattern);
        enroll->lastPattern = 0;
    }
    if (enroll->rulename != 0) {
        internStarRec_PAL_free(enroll->rulename);
        enroll->rulename = 0;
    }
    if (enroll->extension != 0) {
        internStarRec_PAL_free(enroll->extension);
        enroll->extension = 0;
    }
    if (enroll->f72 != 0)
        StarRec_PAL_MutexDeInit(&enroll->f72);
    if (enroll->mutex != 0)
        StarRec_PAL_MutexDeInit(&enroll->mutex);
    if (enroll->f76 != 0)
        StarRec_PAL_MutexDeInit(&enroll->f76);
    if (enroll->f80 != 0)
        StarRec_PAL_MutexDeInit(&enroll->f80);
    SAIPSrc_Destroy(&enroll->source);
    if (enroll->enrollRule != 0) {
        internStarRec_PAL_free(enroll->enrollRule);
        enroll->enrollRule = 0;
    }
    if (enroll->patternname != 0) {
        internStarRec_PAL_free(enroll->patternname);
        enroll->patternname = 0;
    }
    enroll->patternList = 0;
    if (enroll->f56 != 0) {
        GCFStruct_FreeGCFStruct(enroll->f56);
        enroll->f56 = 0;
    }
    if (enroll->f60 != 0) {
        GCFStruct_FreeGCFStruct(enroll->f60);
        enroll->f60 = 0;
    }
    if (enroll->f124 != 0) {
        internStarRec_PAL_free(enroll->f124);
        enroll->f124 = 0;
    }
    if (enroll != 0)
        internStarRec_PAL_free(enroll);
    *handle = 0;
    ret = 0;
    }
    return ret;
}
