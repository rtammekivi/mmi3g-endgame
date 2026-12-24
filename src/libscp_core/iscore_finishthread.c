#include "scp.h"

typedef struct ISCoreCfg {
    const char *name;
    int a4[2];
    const char *okMsg;
    const char *warningMsg;
    const char *invalidMsg;
} ISCoreCfg;

typedef struct ISCoreCheckCb {
    const char *name;
    int (*check)(void *arg);
    void *arg;
    int result;
    struct ISCoreCheckCb *next;
} ISCoreCheckCb;

typedef struct ISCoreVersion {
    unsigned char major;
    unsigned char minor;
    struct ISCoreVersion *next;
} ISCoreVersion;

typedef struct ISCoreVersionCheck {
    const char *name;
    int valid;
    unsigned char major;
    unsigned char minor;
    ISCoreVersion *versions;
    struct ISCoreVersionCheck *next;
} ISCoreVersionCheck;

typedef struct ISCoreString {
    const char *text;
    struct ISCoreString *next;
} ISCoreString;

typedef struct ISCoreStringCheck {
    const char *name;
    const char *value;
    ISCoreString *strings;
    struct ISCoreStringCheck *next;
} ISCoreStringCheck;

typedef struct ISCoreGcf {
    int type;
    int a4[3];
    const char *dest;
} ISCoreGcf;

typedef struct ISCore {
    void *disp;
    void *config;
    void *parser;
    StarRec_PAL_Mutex mutex;
    int a16[3];
    StarRec_PAL_Sema finishSema;
    ISCoreCfg *cfg;
    int state;
    int abort;
    int a44[4];
    StarRec_PAL_Mutex listMutex;
    ISCoreCheckCb *checkCbs;
    void *checkList;
    int a72;
    ISCoreStringCheck *stringChecks;
    ISCoreVersionCheck *versionChecks;
    const char *okMsg;
    const char *warningMsg;
    const char *invalidMsg;
    int a96;
    void *pendingHdr;
    unsigned int result;
} ISCore;

int CDispatcher_AddRespMsgListener(void *d, void *comp, const char *name, void *cb, void *arg);
int CDispatcher_SendMsg2Router(void *d, const char *msg);
int GCFParse_Parse(void *parser, const char *text, ISCoreGcf **result);
int GCFParse_FreeGCFStruct(void *parser, ISCoreGcf *gcf);
int sCheckList_GetElem(void *list, const char *name, void **out) __asm__("FUN_00030ff0");
int sCheckList_AddElem(void **list, const char *name, int result) __asm__("FUN_00030f2c");
void sISCore_SetMode(ISCore *s, const char *name, int result) __asm__("FUN_0002d148");
int sISCore_CheckSendResp(ISCore *s, void *hdr, int result, int error) __asm__("FUN_0002d1c4");
int sISCore_CbDummy(void *c) __asm__("FUN_0002dbd0") __attribute__((visibility("hidden")));
int sISCore_FinishThread(ISCore *s) __asm__("FUN_0002d27c") __attribute__((visibility("hidden")));

static __inline__ int sISCore_RunCheckCbs(ISCore *s)
{
    int ret = 0;
    ISCoreCheckCb *cb;

    if (s == NULL) {
        ret = 1;
    } else {
        cb = s->checkCbs;
        while (cb != NULL && ret == 0) {
            if (StarRec_PAL_MutexWait(s->listMutex) != 0) {
                ret = 7;
            } else {
                if (s->abort == 1) {
                    ret = 4;
                }
                if (StarRec_PAL_MutexSignal(s->listMutex) != 0) {
                    ret = 7;
                }
            }
            if (ret == 0) {
                cb->result = cb->check(cb->arg);
                sISCore_SetMode(s, cb->name, cb->result);
                cb = cb->next;
            }
        }
    }
    return ret;
}

static __inline__ int sISCore_CheckVersions(ISCore *s)
{
    int ret = 0;
    void *elem = NULL;
    int result = 0;
    ISCoreVersionCheck *check;
    ISCoreVersion *version;

    if (s == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        ret = 7;
    } else {
        check = s->versionChecks;
        while (check != NULL && ret == 0) {
            if (check->versions != NULL) {
                if (check->valid == 0) {
                    result = 3;
                } else {
                    version = check->versions;
                    while (version != NULL && ret == 0) {
                        if (check->major != version->major || check->minor < version->minor) {
                            result = 3;
                            version = NULL;
                        } else {
                            version = version->next;
                            result = 1;
                        }
                    }
                }
                ret = sCheckList_GetElem(s->checkList, check->name, &elem);
                if (ret == 0) {
                    ret = 7;
                } else if (ret == 6) {
                    ret = sCheckList_AddElem(&s->checkList, check->name, result);
                    if (ret == 0) {
                        sISCore_SetMode(s, check->name, result);
                    } else {
                        ret = 7;
                    }
                } else {
                    ret = 7;
                }
            }
            check = check->next;
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}

static __inline__ int sISCore_CheckStrings(ISCore *s)
{
    int ret = 0;
    ISCoreString *string = NULL;
    void *elem = NULL;
    int result = 0;
    ISCoreStringCheck *check;

    if (s == NULL) {
        ret = 1;
    } else if (StarRec_PAL_MutexWait(s->mutex) != 0) {
        ret = 7;
    } else {
        check = s->stringChecks;
        while (check != NULL && ret == 0) {
            if (check->strings != NULL) {
                if (check->value == NULL || *check->value == 0) {
                    result = 3;
                } else {
                    string = check->strings;
                    while (string != NULL && ret == 0) {
                        if (StarRec_PAL_strcmp(check->value, string->text) == 0) {
                            string = string->next;
                            result = 1;
                        } else {
                            result = 3;
                            string = NULL;
                        }
                    }
                }
                ret = sCheckList_GetElem(s->checkList, check->name, &elem);
                if (ret == 0) {
                    ret = 7;
                } else if (ret == 6) {
                    ret = sCheckList_AddElem(&s->checkList, check->name, result);
                    if (ret == 0) {
                        sISCore_SetMode(s, check->name, result);
                    } else {
                        ret = 7;
                    }
                } else {
                    ret = 7;
                }
                if (string != NULL) {
                    string = string->next;
                }
            }
            check = check->next;
        }
        if (StarRec_PAL_MutexSignal(s->mutex) != 0) {
            ret = 7;
        }
    }
    return ret;
}

static __inline__ int sISCore_SendResultMsg(ISCore *s)
{
    int ret = 0;
    const char *msg = NULL;
    ISCoreGcf *gcf = NULL;

    if (s == NULL) {
        ret = 1;
    } else {
        switch (s->result) {
        case 1:
            if (s->okMsg != NULL) {
                msg = s->okMsg;
            } else {
                msg = s->cfg->okMsg;
            }
            break;
        case 2:
            if (s->warningMsg != NULL) {
                msg = s->warningMsg;
            } else {
                msg = s->cfg->warningMsg;
            }
            break;
        case 3:
            if (s->invalidMsg != NULL) {
                msg = s->invalidMsg;
            } else {
                msg = s->cfg->invalidMsg;
            }
            break;
        default:
            ret = 7;
            break;
        }
        if (ret == 0 && msg != NULL) {
            if (GCFParse_Parse(s->parser, msg, &gcf) != 0) {
                ret = 7;
            } else {
                if (gcf->type == 1) {
                    if (CDispatcher_AddRespMsgListener(s->disp, (void *)s->cfg->name, gcf->dest, sISCore_CbDummy, s) !=
                        0) {
                        ret = 7;
                    }
                }
                if (GCFParse_FreeGCFStruct(s->parser, gcf) != 0) {
                    ret = 7;
                }
            }
            if (ret == 0) {
                if (CDispatcher_SendMsg2Router(s->disp, msg) != 0) {
                    ret = 7;
                }
            }
        }
    }
    return ret;
}

int sISCore_FinishThread(ISCore *s)
{
    if (s != NULL && StarRec_PAL_SemaSignal(s->finishSema) == 0) {
        if (sISCore_RunCheckCbs(s) == 0 && sISCore_CheckVersions(s) == 0 && sISCore_CheckStrings(s) == 0 &&
            sISCore_SendResultMsg(s) == 0) {
            if (StarRec_PAL_MutexWait(s->mutex) == 0) {
                s->state = 4;
                if (sISCore_CheckSendResp(s, s->pendingHdr, s->result, 0) == 0) {
                    s->pendingHdr = NULL;
                }
                StarRec_PAL_MutexSignal(s->mutex);
            }
        }
    }
    return 0;
}
