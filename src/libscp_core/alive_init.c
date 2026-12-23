#include "scp.h"

typedef struct AliveParams {
    const char *name;
} AliveParams;

typedef struct AliveIn {
    void *disp;
    void *cfg;
    AliveParams *params;
    int a12;
    void *timer;
    int timing;
} AliveIn;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_AddCtrlMsgListener(void *d, const char *name, int type, void *cb, void *arg);
int CDispatcher_AddCallMsgListener(void *d, const char *name, const char *call, const char *params,
                                   const char *results, void *cb, void *arg);
int StarRec_PAL_TimerInitializeTiming(void);
int StarRec_PAL_TimerInit(void **timer, int ms);
int Alive_DeInit(AliveIn **pp);
int Alive_Init(AliveIn **pp, void *disp, void *cfg, AliveParams *params);
int sAlive_CBCtrlReset(void) __asm__("FUN_0002bec8") __attribute__((visibility("hidden")));
int sAlive_CBGetState(void) __asm__("FUN_0002bf74") __attribute__((visibility("hidden")));
int sAlive_CBSetEvent(void) __asm__("FUN_0002c0b4") __attribute__((visibility("hidden")));
int sAlive_CBGetVersion(void) __asm__("FUN_0002c4ac") __attribute__((visibility("hidden")));

static const char invalidCompHandle[] __attribute__((aligned(4))) = "Alive_Init(): invalid parameter 'ppCompHandle'.";
static const char invalidConfigMgr[] __attribute__((aligned(4))) = "Alive_Init(): invalid parameter 'pConfigMgr'.";
static const char invalidCompParams[] __attribute__((aligned(4))) = "Alive_Init(): invalid parameter 'pCompParams'.";
static const char noMemory[] __attribute__((aligned(4))) = "Alive_Init(): no memory available.";
static const char timingFailed[] __attribute__((aligned(4))) = "Alive_Init(): StarRec_PAL_TimerInitializeTiming() failed.";
static const char timerInitFailed[] __attribute__((aligned(4))) = "Alive_Init(): StarRec_PAL_TimerInit() failed.";
static const char getStateResults[] __attribute__((aligned(4))) =
    "error_call_list: LIST (1) OF STRING, alive_error:[ALIVE_OK, ALIVE_ERROR, ALIVE_TIMEOUT]";
static const char noParams[] __attribute__((aligned(4))) = "";
static const char getStateName[] __attribute__((aligned(4))) = "Alive_GetState";
static const char setEventResults[] __attribute__((aligned(4))) = "alive_error:[ALIVE_OK, ALIVE_ERROR, ALIVE_TIMEOUT]";
static const char setEventName[] __attribute__((aligned(4))) = "Alive_SetEvent";
static const char setEventParams[] __attribute__((aligned(4))) =
    "mode:[ALIVE_MODE_SET, ALIVE_MODE_RESET], evnt_cycle_time:INT, evnt_dest_addr:STRING";
static const char getVersionResults[] __attribute__((aligned(4))) =
    "def_version_list: LIST (2) OF STRING, need_version_list: LIST (2) OF STRING, getversion_error:[SSS_OK, SSS_ERROR, SSS_TIMEOUT]";
static const char getVersionName[] __attribute__((aligned(4))) = "Alive_GetVersion";
static const char registerFailed[] __attribute__((aligned(4))) = "Alive_Init(): sAlive_RegisterCallbacks() failed.";

static __inline__ int sAlive_RegisterCallbacks(AliveIn *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddCtrlMsgListener(s->disp, s->params->name, 12, sAlive_CBCtrlReset, s) != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->params->name, getStateName, noParams, getStateResults,
                                                 sAlive_CBGetState, s) != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->params->name, setEventName, setEventParams,
                                                 setEventResults, sAlive_CBSetEvent, s) != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->params->name, getVersionName, noParams,
                                                 getVersionResults, sAlive_CBGetVersion, s) != 0) {
        ret = 4;
    }
    return ret;
}

int Alive_Init(AliveIn **pp, void *disp, void *cfg, AliveParams *params)
{
    int ret = 0;
    AliveIn *s = NULL;

    if (disp == NULL) {
        ret = 1;
    } else if (pp == NULL) {
        CDispatcher_SendError2Router(disp, invalidCompHandle);
        ret = 1;
    } else if (cfg == NULL) {
        CDispatcher_SendError2Router(disp, invalidConfigMgr);
        ret = 1;
    } else if (params == NULL) {
        CDispatcher_SendError2Router(disp, invalidCompParams);
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, sizeof(AliveIn))) == NULL) {
        CDispatcher_SendError2Router(disp, noMemory);
        ret = 1;
    } else {
        s->disp = disp;
        s->cfg = cfg;
        s->params = params;
        if (StarRec_PAL_TimerInitializeTiming() != 0) {
            CDispatcher_SendError2Router(disp, timingFailed);
            ret = 1;
        } else {
            s->timing = 1;
            if (StarRec_PAL_TimerInit(&s->timer, 250) != 0) {
                CDispatcher_SendError2Router(disp, timerInitFailed);
                ret = 1;
            } else if (sAlive_RegisterCallbacks(s) != 0) {
                CDispatcher_SendError2Router(disp, registerFailed);
                ret = 1;
            } else {
                *pp = s;
            }
        }
    }
    if (ret != 0 && s != NULL) {
        Alive_DeInit(&s);
    }
    return ret;
}
