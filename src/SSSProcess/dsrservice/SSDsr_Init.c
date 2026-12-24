/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "dsrservice.h"

int CDispatcher_GetSvcCompHandle(void *router, const char *name, void **handle);
int CDispatcher_AddCallMsgListener(void *router, const char *svc, const char *name, const char *params,
                                   const char *resp, int (*fn)(), void *arg);
int CDispatcher_AddAbrtMsgListener(void *router, const char *svc, const char *name, int (*fn)(), void *arg);
int CDispatcher_AddCtrlMsgListener(void *router, const char *svc, int type, int (*fn)(), void *arg);
int ConfigMgr_GetValueIntegerElemDef(void *mgr, const char *section, const char *key, int elem, int min, int max,
                                     int def, int *value);
int ConfigMgr_GetValueStringDef(void *mgr, const char *section, const char *key, const char *def, const char **value,
                                unsigned int *len);
int StarRec_PAL_ThreadInit(void **thread, const char *name, int prio);
int StarRec_PAL_ThreadCreate(void *thread, int (*fn)(), void *arg);
int StarRec_PAL_SemaInit(void **sema, int count);
int StarRec_PAL_MutexInit(void **mutex);
int StarRec_PAL_TimerInitializeTiming(void);
int StarRec_PAL_TimerInit(void **timer, int ms);
void *internStarRec_PAL_calloc(unsigned int count, unsigned int size);
int AmxSvcComp_AddOutputChannel(int comp, const char *name, int depth, struct AudioStream **channel)
    __asm__("FUN_0806fa5c");
int SSDsr_MapLevel(int level, int *out) __asm__("FUN_080e6418");
int SSDsr_Destroy(struct SSDsr **handle) __asm__("FUN_080e6d44");
int SSDsr_DoRecognizeThread() __asm__("FUN_080f08f4");
int SSDsr_GetParsingResultThread() __asm__("FUN_080f1aa4");
int SSDsr_Reset() __asm__("FUN_080e9bc0");
int DSR_Initialize() __asm__("FUN_080eb79c");
int DSR_StartRecog() __asm__("FUN_080e9248");
int DSR_GetRecogResultCb() __asm__("FUN_080ea360");
int DSR_RecogFromFile() __asm__("FUN_080eaea0");
int DSR_SetStarRecParams() __asm__("FUN_080eb27c");
int DSR_GetStarRecParam() __asm__("FUN_080eb60c");
int DSR_LoadBasicData() __asm__("FUN_080eb9d8");
int DSR_LoadApplicationData() __asm__("FUN_080ebe50");
int DSR_SetSpeakerParams() __asm__("FUN_080ec1cc");
int DSR_GetSpeakerParams() __asm__("FUN_080ec51c");
int DSR_AbortRecog() __asm__("FUN_080ec7b8");
int DSR_LoadPhonetics() __asm__("FUN_080ec9e0");
int DSR_StartTraining() __asm__("FUN_080ecce4");
int DSR_EndTraining() __asm__("FUN_080ecf08");
int DSR_AbortTraining() __asm__("FUN_080ed0d0");
int DSR_GetTrainingParams() __asm__("FUN_080ed298");
int DSR_SetTrainingParams() __asm__("FUN_080ed6d0");
int DSR_GetVersion() __asm__("FUN_080ee0cc");
int DSR_CheckDSR() __asm__("FUN_080ee68c");
int DSR_SetInfoMessage() __asm__("FUN_080eeacc");
int DSR_SetDebugRecording() __asm__("FUN_080efda8");
int DSR_GetRecogInfo() __asm__("FUN_080f002c");
int SSDSR_DeleteFileAvailableCb() __asm__("FUN_080f0570");
int SSDsr_Init(struct SSDsr **handle, void *router, void *configMgr, struct DsrComponent *params)
        __asm__("FUN_080e70a0");

extern char d_08166660[], s_08167050[], s_08167084[], s_0816709c[], s_081670d8[], s_08167110[], s_0816712c[],
    s_08167150[], s_0816718c[], s_081671ac[], s_081671d0[], s_081671dc[], s_08167210[], s_08167258[],
    s_0816727c[], s_081672c8[], s_08167314[], s_08167334[], s_081673a0[], s_081673bc[], s_08167424[],
    s_08167458[], s_08167470[], s_081674b4[], s_081674d4[], s_08167520[], s_08167554[], s_0816758c[],
    s_081675b4[], s_081675c8[], s_08167690[], s_081676bc[], s_081676cc[], s_081676f0[], s_08167728[],
    s_08167750[], s_08167764[], s_08167774[], s_081677d8[], s_08167828[], s_0816783c[], s_08167890[],
    s_081678a4[], s_08167908[], s_0816791c[], s_08167934[], s_08167948[], s_08167970[], s_08167984[],
    s_08167994[], s_081679a8[], s_081679bc[], s_081679cc[], s_081679e0[], s_081679f8[], s_08167a08[],
    s_08167a1c[], s_08167a34[], s_08167a4c[], s_08167a64[], s_08167a78[], s_08167a88[], s_08167a98[],
    s_08167aac[], s_08167ac0[], s_08167ad4[], s_08167af0[], s_08167b08[], s_08167b1c[], s_08167b28[],
    s_08167b40[], s_08167b50[], s_08167b68[], s_08167b7c[], s_08167b90[], s_08167bb0[], s_08167bc8[],
    s_08167be0[], s_08167c58[], s_08167c68[], s_08167ce0[], s_08167cf0[], s_08167da0[], s_08167dbc[],
    s_08167dd0[], s_08167df8[], s_08167e18[], s_08167e30[], s_08167e4c[], s_08167e80[], s_08167e94[],
    s_08167ea4[], s_08167ed8[], s_08167ee8[], s_08167fb4[], s_08167fc8[];

static inline int SSDsr_RunRecogServiceCalls(struct SSDsr *dsr)
{
    int ret;

    if (dsr == 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_SemaInit(&dsr->sema, 0) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->lock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->audioLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->eventLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->fileLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->respLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->sdtLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit((void **)&dsr->f96) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->resetLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_MutexInit(&dsr->timerLock) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_ThreadCreate((void *)dsr->f56[0], SSDsr_DoRecognizeThread, dsr) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_ThreadCreate((void *)dsr->f56[1], SSDsr_GetParsingResultThread, dsr) != 0)
        ret = DSR_ERROR;
    else if (StarRec_PAL_TimerInitializeTiming() != 0)
        ret = DSR_ERROR;
    else {
        dsr->f164 = 1;
        if (StarRec_PAL_TimerInit(&dsr->timer, 250) != 0)
            ret = DSR_ERROR;
        else if (dynstring_init(&dsr->errorMsg) != 0)
            ret = DSR_ERROR;
        else if (dynstring_init(&dsr->id) != 0)
            ret = DSR_ERROR;
        else
            ret = 0;
    }
    return ret;
}

int SSDsr_Init(struct SSDsr **handle, void *router, void *configMgr, struct DsrComponent *params)
{
    int ret;
    struct SSDsr **out = handle;
    struct SSDsr *dsr = 0;
    struct DynString *resp = 0;
    const char *toFile = 0;
    const char *fromFile = 0;
    char *dir = 0;
    unsigned int toFileLen = 0;
    unsigned int fromFileLen = 0;
    int depth = 0;
    int recogLevel = 0;
    int parseLevel = 0;
    int recogPrio = 3;
    int parsePrio = 3;

    if (handle == 0)
        ret = 1;
    else if (*handle != 0)
        ret = 1;
    else if (router == 0)
        ret = 1;
    else if (configMgr == 0)
        ret = 1;
    else if (params == 0)
        ret = 1;
    else {
        dsr = internStarRec_PAL_calloc(1, sizeof(*dsr));
        if (dsr == 0) {
            CDispatcher_SendError2Router(router, s_08167050);
            ret = 1;
        } else {
            dsr->handle = -1;
            dsr->f4 = 0;
            dsr->started = 0;
            dsr->resultState = 0;
            dsr->f16[1] = 0;
            dsr->f16[0] = 0;
            dsr->f16[3] = 0;
            dsr->eventValue = 0;
            dsr->f36 = 0;
            dsr->f16[2] = 0;
            dsr->router = router;
            dsr->response = 0;
            dsr->resetSema = 0;
            dsr->errorMsg = 0;
            dsr->id = 0;
            dsr->file = 0;
            dsr->paramFile = 0;
            dsr->f128[0] = 0;
            dsr->waveHeader = 0;
            dsr->pdb = 0;
            dsr->detected = 0;
            dsr->confirmed = 0;
            dsr->closed = 0;
            dsr->busy = 0;
            dsr->training = 0;
            dsr->f192 = 0;
            dsr->audioState = 0;
            dsr->f200[0] = 0;
            dsr->f200[1] = 0;
            dsr->event = 0;
            dsr->f40 = 0;
            dsr->timer = 0;
            dsr->params = params;
            dsr->f164 = 0;
            dsr->f128[1] = 0;
            dsr->f128[2] = 0;
            dsr->f128[3] = 0;
            dsr->f128[4] = 0;
            dsr->timerStarted = 0;
            dsr->vqv = 0;
            dsr->recording = 0;
            dsr->monitorWrite = 0;
            dsr->grammars = 0;
            if (ConfigMgr_GetValueIntegerElemDef(configMgr, params->name, s_08167084, 0, 5000, 49152, 11025, &dsr->f8)
                    != 0) {
                CDispatcher_SendError2Router(router, s_0816709c);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (CDispatcher_GetSvcCompHandle(router, dsr->params->amxName, (void **)&dsr->f4) != 0) {
                CDispatcher_SendError2Router(router, s_081670d8);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, dsr->params->name, s_08167110, 0, 10, 10000, 100,
                    &depth) != 0) {
                CDispatcher_SendError2Router(router, s_0816709c);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, dsr->params->name, s_0816712c, 0, -3, 3, 0,
                    &recogLevel) != 0) {
                CDispatcher_SendError2Router(router, s_0816709c);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (SSDsr_MapLevel(recogLevel, &recogPrio) != 0) {
                CDispatcher_SendError2Router(router, s_08167150);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (ConfigMgr_GetValueIntegerElemDef(configMgr, dsr->params->name, s_0816718c, 0, -3, 3, 0,
                    &parseLevel) != 0) {
                CDispatcher_SendError2Router(router, s_0816709c);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (SSDsr_MapLevel(parseLevel, &parsePrio) != 0) {
                CDispatcher_SendError2Router(router, s_08167150);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else if (ConfigMgr_GetValueStringDef(configMgr, dsr->params->name, s_081671ac, s_081671d0, &toFile,
                    &toFileLen) != 0) {
                CDispatcher_SendError2Router(router, s_081671dc);
                internStarRec_PAL_free(dsr);
                ret = 1;
            } else {
                dsr->f128[1] = internStarRec_PAL_calloc(toFileLen + 1, 1);
                if (dsr->f128[1] == 0) {
                    CDispatcher_SendError2Router(router, s_08167210);
                    SSDsr_Destroy(&dsr);
                    ret = 1;
                } else if (StarRec_PAL_strncpy((char *)dsr->f128[1], toFile, toFileLen) == 0) {
                    CDispatcher_SendError2Router(router, s_08167210);
                    SSDsr_Destroy(&dsr);
                    ret = 1;
                } else {
                    ((char *)dsr->f128[1])[toFileLen] = 0;
                    if (ConfigMgr_GetValueStringDef(configMgr, dsr->params->name, s_08167258, s_081671d0, &fromFile,
                            &fromFileLen) != 0) {
                        CDispatcher_SendError2Router(router, s_081671dc);
                        internStarRec_PAL_free(dsr);
                        ret = 1;
                    } else {
                        dsr->f128[2] = internStarRec_PAL_calloc(fromFileLen + 1, 1);
                        if (dsr->f128[2] == 0) {
                            CDispatcher_SendError2Router(router, s_0816727c);
                            SSDsr_Destroy(&dsr);
                            ret = 1;
                        } else if (StarRec_PAL_strncpy((char *)dsr->f128[2], fromFile, fromFileLen) == 0) {
                            CDispatcher_SendError2Router(router, s_081672c8);
                            SSDsr_Destroy(&dsr);
                            ret = 1;
                        } else {
                            ((char *)dsr->f128[2])[fromFileLen] = 0;
                            if (SSDSR_GetConfigMMAPDirectory(dsr, configMgr, s_08167314, &dir) != 0) {
                                CDispatcher_SendError2Router(router, s_08167334);
                                SSDsr_Destroy(&dsr);
                                ret = 1;
                            } else {
                                dsr->f128[3] = dir;
                                dir = 0;
                                if (SSDSR_GetConfigMMAPDirectory(dsr, configMgr, s_081673a0, &dir) != 0) {
                                    CDispatcher_SendError2Router(router, s_081673bc);
                                    SSDsr_Destroy(&dsr);
                                    ret = 1;
                                } else {
                                    dsr->f128[4] = dir;
                                    dir = 0;
                                    if (AmxSvcComp_AddOutputChannel(dsr->f4, *dsr->params->channels, depth,
                                            &dsr->audio) != 0) {
                                        CDispatcher_SendError2Router(router, s_08167424);
                                        SSDsr_Destroy(&dsr);
                                        ret = 1;
                                    } else {
                                        dsr->monitorWrite = dsr->params->monitorWrite;
                                        if (StarRec_PAL_ThreadInit((void **)&dsr->f56[0], s_08167458, recogPrio) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167470);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (StarRec_PAL_ThreadInit((void **)&dsr->f56[1], s_081674b4, parsePrio)
                                                != 0) {
                                            CDispatcher_SendError2Router(router, s_081674d4);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (SSDsr_RunRecogServiceCalls(dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167520);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCtrlMsgListener(router, dsr->params->name, 12,
                                                SSDsr_Reset, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167554);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_init(&resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_0816758c);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_081675b4, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_081676bc, s_081676cc, resp->text, DSR_Initialize, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167750, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167764, s_08167774, resp->text, DSR_StartRecog, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_081677d8, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167828, d_08166660, resp->text, DSR_GetRecogResultCb, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddAbrtMsgListener(router, dsr->params->name,
                                                s_08167828, DSR_GetRecogResultCb, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_0816783c, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167890, s_081678a4, resp->text, DSR_RecogFromFile, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddAbrtMsgListener(router, dsr->params->name,
                                                s_08167890, DSR_RecogFromFile, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167908, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_0816791c, s_08167934, resp->text, DSR_SetStarRecParams, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167948, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167970, s_08167984, resp->text, DSR_GetStarRecParam, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167994, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_081679a8, s_081679bc, resp->text, DSR_LoadBasicData, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_081679cc, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_081679e0, s_081679f8, resp->text, DSR_LoadApplicationData, dsr) != 0)
                                                {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167a08, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167a1c, s_08167a34, resp->text, DSR_SetSpeakerParams, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167a08, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167a4c, s_08167a34, resp->text, DSR_GetSpeakerParams, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167a64, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167a78, d_08166660, resp->text, DSR_AbortRecog, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167a88, d_08166660, s_08167a98, DSR_GetErrorMsg, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167aac, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167ac0, s_08167ad4, resp->text, DSR_LoadPhonetics, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167af0, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167b08, s_08167b1c, resp->text, DSR_StartTraining, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167b28, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167b40, d_08166660, resp->text, DSR_EndTraining, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167b50, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167b68, d_08166660, resp->text, DSR_AbortTraining, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167b7c, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167bb0, s_08167b90, resp->text, DSR_GetTrainingParams, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167908, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167bc8, s_08167b90, resp->text, DSR_SetTrainingParams, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167be0) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167c58, d_08166660, resp->text, DSR_GetVersion, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167c68) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167ce0, s_08167cf0, resp->text, DSR_CheckDSR, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167da0, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167dbc, s_08167dd0, resp->text, DSR_SetInfoMessage, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167df8, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167e18, s_08167e30, resp->text, DSR_SetDebugRecording, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167e4c, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167e80, s_08167e94, resp->text, DSR_GetRecogInfo, dsr) != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167ea4, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167ed8, s_08167ee8, resp->text, SSDSR_DeleteFileAvailableCb, dsr)
                                                != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_reset(resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167728);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_append(resp, s_08167ea4, s_081675c8) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167690);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (CDispatcher_AddCallMsgListener(router, dsr->params->name,
                                                s_08167fb4, s_08167ee8, resp->text, SSDSR_DeleteFileAvailableCb, dsr)
                                                != 0) {
                                            CDispatcher_SendError2Router(router, s_081676f0);
                                            dynstring_deInit(&resp);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else if (dynstring_deInit(&resp) != 0) {
                                            CDispatcher_SendError2Router(router, s_08167fc8);
                                            SSDsr_Destroy(&dsr);
                                            ret = 1;
                                        } else {
                                            resp = 0;
                                            *out = dsr;
                                            ret = 0;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}
