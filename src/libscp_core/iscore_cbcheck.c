#include "scp.h"

typedef struct ISCoreCfg {
    const char *name;
    int mode;
    const char **ignoreList;
} ISCoreCfg;

typedef struct ISCorePreCheckCb {
    int (*check)(void *arg, const char *section);
    void *arg;
    struct ISCorePreCheckCb *next;
} ISCorePreCheckCb;

typedef struct ISCore {
    void *disp;
    void *config;
    void *parser;
    StarRec_PAL_Mutex mutex;
    int a16[4];
    ISCoreCfg *cfg;
    int state;
    int abort;
    int a44;
    ISCorePreCheckCb *preCheckCbs;
    int a52;
    void *ignoreList;
    int a60[6];
    char *okMsg;
    char *warningMsg;
    char *errorMsg;
    char *section;
    void *pendingHdr;
    int result;
    void *timer;
    int a112;
    int timeout;
    int timerId;
} ISCore;

int CDispatcher_SendError2Router(void *d, const char *text);
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **value,
                                 int *len);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int GCFStruct_CreateRespHeader(int *gcf, void **hdr);
int GCFStruct_GetString(int *gcf, const char *name, const char **value);
int StarRec_PAL_TimerStart(void *timer, int ms, int (*cb)(void *timer, void *arg), void *arg, int *id);
int StarRec_PAL_TimerStop(void *timer, int id);
int sISCore_Reset(ISCore *s) __asm__("FUN_0002ce44");
int sISCore_Interrupt(ISCore *s) __asm__("FUN_0002cf0c");
int sISCore_Finish(ISCore *s) __asm__("FUN_0002d078");
int sISCore_CheckSendResp(ISCore *s, void *hdr, int result, int error) __asm__("FUN_0002d1c4");
int ISCore_SetDefVerStr(ISCore *s, const char *name, const char *ver) __asm__("FUN_0002dc10");
int sISCore_CBCheckTimeout(void *timer, void *core) __asm__("FUN_0002ef80") __attribute__((visibility("hidden")));
int sStrNode_PushN(void **list, const char *s, unsigned int len) __asm__("FUN_000310cc");
int sStrNode_FreeAll(void **list) __asm__("FUN_000311f8");
int sISCore_CBCheck(ISCore *c, int *call) __asm__("FUN_0002de60");

static const char invalidParameter[] __attribute__((aligned(4))) = "sISCore_CBCheck(): invalid parameter.";
static const char createRespHeaderFailed[] __attribute__((aligned(4))) =
    "sISCore_CBCheck(): GCFStruct_CreateRespHeader() failed.";
static const char mutexWaitFailed[] __attribute__((aligned(4))) = "sISCore_CBCheck(): StarRec_PAL_MutexWait() failed.";
const char invalidState[] __asm__("d_00050800") __attribute__((visibility("hidden"), aligned(4))) =
    "ISCore_GetDefVerStr(): invalid state.";
static const char resetFailed[] __attribute__((aligned(4))) = "sISCore_CBCheck(): sISCore_Reset() failed.";
static const char finishThreadStartFailed[] __attribute__((aligned(4))) =
    "sISCore_CBCheck(): sISCore_FinishThreadStart().";
static const char sysConfigName[] __attribute__((aligned(4))) = "sys_config";
static const char getStringFailed[] __attribute__((aligned(4))) = "sISCore_CBCheck(): GCFStruct_GetString() failed.";
static const char callocFailed[] __attribute__((aligned(4))) = "sISCore_CBCheck(): StarRec_PAL_calloc() failed.";
static const char checkTimeoutKey[] __attribute__((aligned(4))) = "ISCore_CheckTimeout";
static const char msgCallSuccessKey[] __attribute__((aligned(4))) = "ISCore_MsgCallSuccess";
static const char msgCallWarningKey[] __attribute__((aligned(4))) = "ISCore_MsgCallWarning";
static const char msgCallErrorKey[] __attribute__((aligned(4))) = "ISCore_MsgCallError";
static const char ignoreCheckListKey[] __attribute__((aligned(4))) = "ISCore_IgnoreCheckList";
static const char getConfigFileEntriesFailed[] __attribute__((aligned(4))) =
    "sISCore_CBCheck(): sISCore_GetConfigFileEntries() failed.";
static const char timerStartFailed[] __attribute__((aligned(4))) =
    "sISCore_CBCheck(): StarRec_PAL_TimerStart() failed.";
static const char mutexSignalFailed[] __attribute__((aligned(4))) =
    "sISCore_CBCheck(): StarRec_PAL_MutexSignal() failed.";
static const char systemId[] __attribute__((aligned(4))) = "ID_IS";
static const char systemVersion[] __attribute__((aligned(4))) = "1.0.3";
static const char setDefVerStrFailed[] __attribute__((aligned(4))) =
    "sISCore_CBCheck(): sISCore_SetDefVerStr() failed.";
static const char checkCbFailed[] __attribute__((aligned(4))) = "sISCore_CBCheck(): fpCheckCb() failed.";

static __inline__ __attribute__((always_inline)) int sISCore_GetConfigFileEntries(ISCore *s)
{
    int ret = 0;
    const char *value = NULL;
    int len = 0;
    int rc;
    int i;
    const char **ignore;

    if (s == NULL) {
        ret = 1;
    } else {
        if (ConfigMgr_GetValueIntegerElemDef(s->config, s->section, checkTimeoutKey, 0, 0, 60000, 30000,
                                             &s->timeout) != 0) {
            ret = 7;
        } else {
            rc = ConfigMgr_GetValueString(s->config, s->section, msgCallSuccessKey, &value, &len);
            switch (rc) {
            case 0:
                s->okMsg = internStarRec_PAL_calloc(len + 1, 1);
                if (s->okMsg == NULL) {
                    ret = 5;
                } else {
                    StarRec_PAL_strncpy(s->okMsg, value, len);
                }
                break;
            case 9:
                break;
            default:
                ret = 7;
                break;
            }
            if (ret == 0) {
                rc = ConfigMgr_GetValueString(s->config, s->section, msgCallWarningKey, &value, &len);
                switch (rc) {
                case 0:
                    s->warningMsg = internStarRec_PAL_calloc(len + 1, 1);
                    if (s->warningMsg == NULL) {
                        ret = 5;
                    } else {
                        StarRec_PAL_strncpy(s->warningMsg, value, len);
                    }
                    break;
                case 9:
                    break;
                default:
                    ret = 7;
                    break;
                }
                if (ret == 0) {
                    rc = ConfigMgr_GetValueString(s->config, s->section, msgCallErrorKey, &value, &len);
                    switch (rc) {
                    case 0:
                        s->errorMsg = internStarRec_PAL_calloc(len + 1, 1);
                        if (s->errorMsg == NULL) {
                            ret = 5;
                        } else {
                            StarRec_PAL_strncpy(s->errorMsg, value, len);
                        }
                        break;
                    case 9:
                        break;
                    default:
                        ret = 7;
                        break;
                    }
                    if (ret == 0) {
                        i = 0;
                        for (;;) {
                            rc = ConfigMgr_GetValueStringElem(s->config, s->section, ignoreCheckListKey, i, &value,
                                                          &len);
                            switch (rc) {
                            case 0:
                                ret = sStrNode_PushN(&s->ignoreList, value, len);
                                break;
                            case 9:
                                if (i == 0 && s->cfg->ignoreList != NULL) {
                                    ignore = s->cfg->ignoreList;
                                    while (*ignore != NULL && ret == 0) {
                                        ret = sStrNode_PushN(&s->ignoreList, *ignore, StarRec_PAL_strlen(*ignore));
                                        if (ret == 0) {
                                            ignore++;
                                        }
                                    }
                                }
                                break;
                            default:
                                ret = 7;
                                break;
                            }
                            if (rc != 0 || ret != 0) {
                                break;
                            }
                            i++;
                        }
                    }
                }
            }
        }
    }
    if (ret != 0) {
        if (s != NULL) {
            if (s->okMsg != NULL) {
                internStarRec_PAL_free(s->okMsg);
            }
            if (s->warningMsg != NULL) {
                internStarRec_PAL_free(s->warningMsg);
            }
            if (s->errorMsg != NULL) {
                internStarRec_PAL_free(s->errorMsg);
            }
            if (s->ignoreList != NULL) {
                sStrNode_FreeAll(&s->ignoreList);
            }
        }
    }
    return ret;
}

int sISCore_CBCheck(ISCore *c, int *call)
{
    ISCore *s = c;
    int ret = 0;
    int error = 0;
    void *hdr = NULL;
    const char *section = NULL;
    int started = 0;
    ISCorePreCheckCb *cb;

    if (s == NULL) {
        ret = 1;
    } else if (call == NULL) {
        CDispatcher_SendError2Router(s->disp, invalidParameter);
        ret = 1;
    } else if (*call != 1) {
        CDispatcher_SendError2Router(s->disp, invalidParameter);
        ret = 1;
    } else if (GCFStruct_CreateRespHeader(call, &hdr) != 0) {
        CDispatcher_SendError2Router(s->disp, createRespHeaderFailed);
        ret = 1;
    } else {
        if (StarRec_PAL_MutexWait(s->mutex) != 0) {
            CDispatcher_SendError2Router(s->disp, mutexWaitFailed);
            error = 7;
        } else {
            if (s->state != 0 && s->state != 4) {
                CDispatcher_SendError2Router(s->disp, invalidState);
                error = 2;
            } else if (sISCore_Reset(s) != 0) {
                CDispatcher_SendError2Router(s->disp, resetFailed);
                error = 7;
            } else {
                s->pendingHdr = hdr;
                if (s->cfg->mode == 0) {
                    s->state = 1;
                    s->result = 1;
                    if (sISCore_Finish(s) != 0) {
                        CDispatcher_SendError2Router(s->disp, finishThreadStartFailed);
                        error = 7;
                    }
                    started = 1;
                } else if (GCFStruct_GetString(call, sysConfigName, &section) != 0) {
                    CDispatcher_SendError2Router(s->disp, getStringFailed);
                    error = 2;
                } else {
                    s->section = internStarRec_PAL_calloc(StarRec_PAL_strlen(section) + 1, 1);
                    if (s->section == NULL) {
                        CDispatcher_SendError2Router(s->disp, callocFailed);
                        error = 7;
                    } else {
                        StarRec_PAL_strcpy(s->section, section);
                        if (sISCore_GetConfigFileEntries(s) != 0) {
                            CDispatcher_SendError2Router(s->disp, getConfigFileEntriesFailed);
                            error = 7;
                        } else if (s->timeout > 0) {
                            if (StarRec_PAL_TimerStart(s->timer, s->timeout, sISCore_CBCheckTimeout, s,
                                                       &s->timerId) != 0) {
                                CDispatcher_SendError2Router(s->disp,
                                                             timerStartFailed);
                                error = 7;
                            }
                        }
                        s->state = 1;
                    }
                }
            }
            if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
                CDispatcher_SendError2Router(s->disp, mutexSignalFailed);
                error = 7;
            }
        }
        if (error == 0 && s->cfg->mode == 1) {
            if (ISCore_SetDefVerStr(s, systemId, systemVersion) != 0) {
                CDispatcher_SendError2Router(s->disp, setDefVerStrFailed);
                error = 7;
            } else {
                cb = s->preCheckCbs;
                while (cb != NULL && error == 0) {
                    error = cb->check(cb->arg, s->section);
                    if (error != 0) {
                        CDispatcher_SendError2Router(s->disp, checkCbFailed);
                    } else {
                        cb = cb->next;
                        started = 1;
                    }
                }
            }
        }
        if (error != 0) {
            StarRec_PAL_MutexWait(s->mutex);
            if (started == 1) {
                sISCore_Interrupt(s);
            }
            if (s->timerId > 0) {
                StarRec_PAL_TimerStop(s->timer, s->timerId);
                s->timerId = 0;
            }
            sISCore_CheckSendResp(s, hdr, 0, error);
            s->pendingHdr = NULL;
            ret = 1;
            StarRec_PAL_MutexSignal(s->mutex);
        }
    }
    return ret;
}
