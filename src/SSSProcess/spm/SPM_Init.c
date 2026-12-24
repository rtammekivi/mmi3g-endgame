/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "callback.h"

typedef _Bool bool;

struct Tracer;

int ConfigMgr_GetValueIntegerElemDef(void *config, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int ConfigMgr_GetValueStringDef(void *config, const char *section, const char *key, const char *def,
                                const char **value, int *length);
int CDispatcher_AddCallMsgListener(void *cdispatcher, void *service, const char *name, const char *in,
                                   const char *out, int (*fn)(void *data, struct GCFStruct *msg), void *data);
int CDispatcher_AddAbrtMsgListener(void *cdispatcher, void *service, const char *name, int (*fn)(int a0, int a1),
                                   void *data);
int CDispatcher_AddCtrlMsgListener(void *cdispatcher, void *service, int ctrl, int (*fn)(void *data), void *data);
int Tracer_Init(struct Tracer **tracer, const char *file);
int Tracer_DeInit(struct Tracer **tracer);
int Tracer_GetTraceObject(struct Tracer *tracer, const char *name, int *size, int *elemSize, int *elemNo);
int Tracer_AddTraceObject(struct Tracer *tracer, const char *name, int size, int elemNo, int elemSize);
int Tracer_SetTraceObject(struct Tracer *tracer, const char *name, int size, int elemNo, int elemSize);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_MutexDeInit(void **mutex);
void *StarRec_PAL_memcpy(void *dst, const void *src, unsigned size);
void *internStarRec_PAL_malloc(unsigned size);
int dynstring_init(char ***str);
int dynstring_deInit(char ***str);
int SCLList_Create(void **lists, int size) __asm__("FUN_08083d8c");
void *SPMConvert_Create(int queueSize, void *lists, void *cdispatcher, struct Tracer *tracer, void *traceMutex,
                        int conversionSwitch, int maxSuffix, int errorTolerance, int errorStrictness)
    __asm__("FUN_08077d68");
void *SPMMatch_Create(int queueSize, void *lists, void *cdispatcher, struct Tracer *tracer, void *traceMutex,
                      int maxListAlloc) __asm__("FUN_08080de8");
int SPM_DeInit(struct SPM **instance) __asm__("FUN_08074b6c");
int SPM_ConfigCB(void *data, struct GCFStruct *msg) __asm__("FUN_08071a44");
int SPM_ConvertListCB(void *data, struct GCFStruct *msg) __asm__("FUN_08071dd4");
int SPM_ConvertListAbortCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072588");
int SPM_ConvertListGetStatusCB(void *data, struct GCFStruct *msg) __asm__("FUN_080722e4");
int SPM_ConvertListWaitCB(void *data, struct GCFStruct *msg) __asm__("FUN_080723ac");
int SPM_AbortConvertListWaitCB(int a0, int a1) __asm__("FUN_08072524");
int SPM_MatchPrepareCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072c70");
int SPM_MatchCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072758");
int SPM_MatchAbortCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073260");
int SPM_MatchGetStatusCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072fb4");
int SPM_MatchWaitCB(void *data, struct GCFStruct *msg) __asm__("FUN_0807307c");
int SPM_AbortMatchWaitCB(int a0, int a1) __asm__("FUN_08073218");
int SPM_MatchResetResultCB(void *data, struct GCFStruct *msg) __asm__("FUN_080737cc");
int SPM_ConvertListAvailableCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073964");
int SPM_ConvertListDeleteCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073a6c");
int SPM_ResultListDeleteCB(void *data, struct GCFStruct *msg) __asm__("FUN_08074894");
int SPM_MatchGetResultCB(void *data, struct GCFStruct *msg) __asm__("FUN_0807344c");
int SPM_GetVersionCB(void *data, struct GCFStruct *msg) __asm__("FUN_08074088");
int SPM_GetVersionInfoCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073b50");
int SPM_CheckLanguageSupportCB(void *data, struct GCFStruct *msg) __asm__("FUN_080743ec");
int SPM_CtrlResetCB(void *data) __asm__("FUN_0807180c");
bool SPM_Init(struct SPM **instance, void *cdispatcher, void *config, struct SPMCallbacks *callbacks)
    __asm__("FUN_08074c68");

extern char s_081441e4[], s_081443b8[], s_08146eb0[], s_08146f5c[], s_08146f9c[], s_08146fb0[], s_08146fc0[],
    s_08146fd0[], s_08146fe0[], s_08146ff4[], s_08147000[], s_08147010[], s_08147028[], s_08147040[], s_0814704c[],
    s_08147078[], s_081470ac[], s_081470bc[], s_081470d0[], s_081470e0[], s_081470f4[], s_0814710c[], s_08147124[],
    s_08147134[], s_08147148[], s_08147158[], s_08147168[], s_08147178[], s_081471a0[], s_081471cc[], s_081471f8[],
    s_08147208[], s_08147348[], s_08147378[], s_08147384[], s_08147608[], s_08147648[], s_08147658[], s_08147728[],
    s_0814776c[], s_08147784[], s_081477c4[], s_081477e0[], s_0814782c[], s_08147840[], s_08147880[], s_081478d0[],
    s_081478e4[], s_08147920[], s_08147964[], s_08147970[], s_081479a4[], s_081479e0[], s_081479f0[], s_08147a34[],
    s_08147a48[], s_08147a90[], s_08147aa0[], s_08147ae0[], s_08147b28[], s_08147b40[], s_08147b80[], s_08147b94[],
    s_08147bb0[], s_08147bf4[], s_08147c0c[], s_08147c50[], s_08147c68[], s_08147cb0[], s_08147cf0[], s_08147d38[],
    s_08147d4c[], s_08147dd4[], s_08147e1c[], s_08147e98[], s_08147ea8[], s_08147ebc[], s_08147ef0[], s_08147f28[],
    s_08147f44[], s_08147f60[], s_08147fa8[], s_08147fe0[];

static inline int InitTracer(struct SPM *spm, void *config, struct Tracer **tracer)
{
    int ret = 1;
    char *name = 0;
    int length = 0;
    int persistSize = 0;
    int persistElemSize = 0;
    int persistElemNo = 0;
    int tempSize = 0;
    int tempElemSize = 0;
    int tempElemNo = 0;
    int resSize = 0;
    int resElemSize = 0;
    int resElemNo = 0;
    const char *file = 0;
    int value = 0;
    int err;

    if (spm == 0 || config == 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_081470ac, 0, -1, 100000000, -1, &resSize) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_081470bc, 0, -1, 100000000, -1, &resElemSize) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_081470d0, 0, -1, 100, -1, &resElemNo) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_081470e0, 0, -1, 100000000, -1, &persistSize) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_081470f4, 0, -1, 100000000, -1,
             &persistElemSize) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_0814710c, 0, -1, 100, -1, &persistElemNo) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147124, 0, -1, 100000000, -1, &tempSize) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147134, 0, -1, 100000000, -1, &tempElemSize) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147040, 0, 1, 10000, 100, &tempElemNo) != 0)
        ret = 0;
    else if (ConfigMgr_GetValueStringDef(config, s_08146f9c, s_08147148, s_08147158, &file, &length) != 0)
        ret = 0;
    else if ((name = internStarRec_PAL_malloc(length + 1)) == 0)
        ret = 0;
    else if (StarRec_PAL_memcpy(name, file, length) == 0)
        ret = 0;
    else
        name[length] = 0;
    if (ret == 1) {
        if (Tracer_Init(tracer, name) != 0 || tracer == 0 || *tracer == 0) {
            ret = 0;
        } else {
            err = Tracer_GetTraceObject(*tracer, s_08147168, &value, &value, &value);
            if (err == 2) {
                if (Tracer_AddTraceObject(*tracer, s_08147168, persistSize, persistElemNo, persistElemSize) != 0)
                    ret = 0;
            } else if (err != 0) {
                ret = 0;
            }
        }
        if (ret == 1 && tracer != 0) {
            err = Tracer_GetTraceObject(*tracer, s_081441e4, &value, &value, &value);
            if (err == 2) {
                if (Tracer_AddTraceObject(*tracer, s_081441e4, tempSize, tempElemNo, tempElemSize) != 0)
                    ret = 0;
            } else if (err == 0) {
                if (Tracer_DeleteElemsOfTraceObject(*tracer, s_081441e4) != 0) {
                    ret = 0;
                } else {
                    err = Tracer_SetTraceObject(*tracer, s_081441e4, tempSize, tempElemNo, tempElemSize);
                    if (err != 0) {
                        if (err < 4 || err > 5)
                            ret = 0;
                    }
                }
            } else {
                ret = 0;
            }
        }
        if (ret == 1 && tracer != 0) {
            err = Tracer_GetTraceObject(*tracer, s_08146f5c, &value, &value, &value);
            if (err == 2) {
                if (Tracer_AddTraceObject(*tracer, s_08146f5c, resSize, resElemNo, resElemSize) != 0)
                    ret = 0;
            } else if (err != 0) {
                ret = 0;
            }
        }
    }
    if (name != 0)
        internStarRec_PAL_free(name);
    if (ret == 0 && tracer != 0 && *tracer != 0)
        Tracer_DeInit(tracer);
    return ret;
}

bool SPM_Init(struct SPM **instance, void *cdispatcher, void *config, struct SPMCallbacks *callbacks)
{
    bool err = 0;
    char **str = 0;
    struct SPM *spm = 0;
    int queueDepth = 0;
    int maxNoSCL = 0;
    int maxListAlloc = 0;
    int conversionSwitch = 0;
    int maxSuffix = 0;
    int errorTolerance = 0;
    int errorStrictness = 0;
    struct Tracer *tracer = 0;

    if (instance == 0 || cdispatcher == 0 || config == 0 || callbacks == 0 ||
        (spm = internStarRec_PAL_malloc(sizeof(struct SPM))) == 0) {
        err = 1;
    } else {
        spm->cdispatcher = cdispatcher;
        spm->callbacks = callbacks;
        spm->lists = 0;
        spm->traceMutex = 0;
        spm->tracer = 0;
        spm->converter = 0;
        spm->matcher = 0;
        spm->confMatrix = 0;
        spm->confMatrixPath = 0;
        spm->text = 0;
    }
    if (!err && spm != 0) {
        if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08146fb0, 0, 1, 100, 10, &queueDepth) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08146fc0, 0, 0, 100, 0,
                 &spm->maxRecogResults) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08146fd0, 0, 0x10000, 0x4000000, 0x100000,
                 &maxListAlloc) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08146fe0, 0, 0, 2, 2, &conversionSwitch) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08146ff4, 0, 1000, 30000, 15000,
                 &maxSuffix) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147000, 0, 0, 1, 0, &spm->tracing) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147010, 0, 0, 1, 0, &errorTolerance) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147028, 0, 0, 1, 0, &errorStrictness) != 0)
            err = 1;
        else if (ConfigMgr_GetValueIntegerElemDef(config, s_08146f9c, s_08147040, 0, 1, 10000, 100, &maxNoSCL) != 0)
            err = 1;
    }
    if (!err && spm != 0) {
        if (SCLList_Create(&spm->lists, maxNoSCL) != 1) {
            CDispatcher_SendError2Router(cdispatcher, s_0814704c);
            err = 1;
        } else if (dynstring_init(&spm->text) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08146eb0);
            err = 1;
        } else if (spm->tracing == 1) {
            if (StarRec_PAL_MutexInit(&spm->traceMutex) != 0) {
                spm->tracing = 0;
                CDispatcher_SendError2Router(cdispatcher, s_08147078);
                err = 1;
            } else if (InitTracer(spm, config, &tracer) != 1) {
                spm->tracing = 0;
                StarRec_PAL_MutexDeInit(&spm->traceMutex);
                CDispatcher_SendError2Router(cdispatcher, s_08147178);
            } else {
                spm->tracer = tracer;
            }
        }
        if (!err) {
            if ((spm->converter = SPMConvert_Create(queueDepth, spm->lists, cdispatcher, spm->tracer, spm->traceMutex,
                conversionSwitch, maxSuffix, errorTolerance, errorStrictness)) == 0) {
                CDispatcher_SendError2Router(cdispatcher, s_081471a0);
                err = 1;
            } else {
                if ((spm->matcher = SPMMatch_Create(queueDepth, spm->lists, cdispatcher, spm->tracer, spm->traceMutex,
                    maxListAlloc)) == 0) {
                    CDispatcher_SendError2Router(cdispatcher, s_081471cc);
                    err = 1;
                }
            }
        }
    }
    if (!err && spm != 0) {
        if (dynstring_init(&str) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08146eb0);
            err = 1;
        } else if (dynstring_append(str, s_081471f8, s_08147208) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147348);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147378, s_08147384, *str,
                   SPM_ConfigCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147608);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147648, s_08147658, *str,
                   SPM_ConvertListCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147728);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_0814776c, s_081443b8, *str,
                   SPM_ConvertListAbortCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147784);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_081477c4, s_081443b8, *str,
                   SPM_ConvertListGetStatusCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081477e0);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_0814782c, s_081443b8, *str,
                   SPM_ConvertListWaitCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147840);
            err = 1;
        } else if (CDispatcher_AddAbrtMsgListener(cdispatcher, spm->callbacks->f0, s_0814782c,
                   SPM_AbortConvertListWaitCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147880);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_081478d0, s_081478e4, *str,
                   SPM_MatchPrepareCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147920);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147964, s_08147970, *str,
                   SPM_MatchCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081479a4);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_081479e0, s_081443b8, *str,
                   SPM_MatchAbortCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081479f0);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147a34, s_081443b8, *str,
                   SPM_MatchGetStatusCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147a48);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147a90, s_081443b8, *str,
                   SPM_MatchWaitCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147aa0);
            err = 1;
        } else if (CDispatcher_AddAbrtMsgListener(cdispatcher, spm->callbacks->f0, s_08147a90, SPM_AbortMatchWaitCB,
                   spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147ae0);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147b28, s_081443b8, *str,
                   SPM_MatchResetResultCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147b40);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147b94, s_08147b80, *str,
                   SPM_ConvertListAvailableCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147bb0);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147bf4, s_08147b80, *str,
                   SPM_ConvertListDeleteCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147c0c);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147c50, s_08147c68, *str,
                   SPM_ResultListDeleteCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147cb0);
            err = 1;
        } else if (dynstring_reset(str) != 0 || dynstring_append(str, s_08147cf0, s_08147208) != 0) {
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147d38, s_08147d4c, *str,
                   SPM_MatchGetResultCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147dd4);
            err = 1;
        } else if (dynstring_reset(str) != 0 || dynstring_reset(str) != 0) {
            err = 1;
        } else if (dynstring_append(str, s_08147e1c) != 0) {
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147e98, s_081443b8, *str,
                   SPM_GetVersionCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147f60);
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147ea8, s_08147ebc, *str,
                   SPM_GetVersionInfoCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147f60);
            err = 1;
        } else if (dynstring_reset(str) != 0 || dynstring_append(str, s_08147ef0, s_08147208) != 0) {
            err = 1;
        } else if (CDispatcher_AddCallMsgListener(cdispatcher, spm->callbacks->f0, s_08147f28, s_08147f44, *str,
                   SPM_CheckLanguageSupportCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147f60);
            err = 1;
        } else if (CDispatcher_AddCtrlMsgListener(cdispatcher, spm->callbacks->f0, 12, SPM_CtrlResetCB, spm) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08147fa8);
            err = 1;
        }
    }
    if (str != 0 && dynstring_deInit(&str) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08147fe0);
        err = 1;
    }
    if (err == 1 && spm != 0)
        SPM_DeInit(&spm);
    if (instance != 0)
        *instance = spm;
    return err;
}
