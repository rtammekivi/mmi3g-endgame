#include "scp.h"

typedef struct ISCoreCfg {
    void *name;
    int doCheck;
} ISCoreCfg;

typedef struct ISCore {
    void *disp;
    void *config;
    void *parser;
    StarRec_PAL_Mutex mutex;
    StarRec_PAL_Thread checkThread;
    StarRec_PAL_Sema checkSema;
    StarRec_PAL_Thread abortThread;
    StarRec_PAL_Sema abortSema;
    ISCoreCfg *cfg;
    int state;
    int mode;
    int result;
    void *checkList;
    void *abortList;
    int a56;
    StarRec_PAL_Mutex listMutex;
    int a64[2];
    int data;
    int a76[7];
    int timeout;
    void *timer;
    int timing;
    int a116[2];
} ISCore;

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_AddPreDeInitListener(void *d, void *cb, void *arg);
int CDispatcher_AddCtrlMsgListener(void *d, void *comp, int type, void *cb, void *arg);
int CDispatcher_AddCallMsgListener(void *d, void *comp, const char *name, const char *params, const char *results,
                                   void *cb, void *arg);
int CDispatcher_AddAbrtMsgListener(void *d, void *comp, const char *name, void *cb, void *arg);
int ConfigMgr_GetValueIntegerElemDef(void *c, void *section, const char *key, int index, int min, int max, int def,
                                     int *out);
int GCFParse_DeInit(void *parser);
int StarRec_PAL_TimerInitializeTiming(void);
int StarRec_PAL_TimerUninitializeTiming(void);
int StarRec_PAL_TimerInit(void *timer, int interval);
int StarRec_PAL_TimerDeInit(void *timer);
int sISCore_PreDeInit(void *c) __asm__("FUN_0002ef28") __attribute__((visibility("hidden")));
int sISCore_CbCtrl(void *c) __asm__("FUN_0002ee94") __attribute__((visibility("hidden")));
int sISCore_CbDummy(void *c) __asm__("FUN_0002dbd0") __attribute__((visibility("hidden")));
int sISCore_CbCheck(void *c) __asm__("FUN_0002de60") __attribute__((visibility("hidden")));
int sISCore_CbCheckAbrt(void *c) __asm__("FUN_0002e438") __attribute__((visibility("hidden")));
int sISCore_CbGetCheckList(void *c) __asm__("FUN_0002e51c") __attribute__((visibility("hidden")));
int sISCore_CbGetVersionList(void *c) __asm__("FUN_0002e7b0") __attribute__((visibility("hidden")));
int sISCore_CbGetErrorList(void *c) __asm__("FUN_0002eb3c") __attribute__((visibility("hidden")));
int sISCore_CbGetWarningList(void *c) __asm__("FUN_0002ece8") __attribute__((visibility("hidden")));

static __inline__ int sISCore_RegisterCallbacks(ISCore *s)
{
    int ret = 0;

    if (s == NULL) {
        ret = 1;
    } else if (CDispatcher_AddPreDeInitListener(s->disp, sISCore_PreDeInit, s) != 0
               || CDispatcher_AddCtrlMsgListener(s->disp, s->cfg->name, 12, sISCore_CbCtrl, s) != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, "Integrity", "", "", sISCore_CbDummy, s) != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, "Integrity_Check", "sys_config:STRING",
                                                 "check_result:[INTEGRITY_CHECK_OK, INTEGRITY_CHECK_INVALID, "
                                                 "INTEGRITY_CHECK_WARNING, INTEGRITY_CHECK_ERROR], "
                                                 "check_error:[INTEGRITY_OK, INTEGRITY_ERROR, INTEGRITY_BUSY, "
                                                 "INTEGRITY_ABORTED, INTEGRITY_TIMEOUT]",
                                                 sISCore_CbCheck, s)
                      != 0
               || CDispatcher_AddAbrtMsgListener(s->disp, s->cfg->name, "Integrity_Check", sISCore_CbCheckAbrt, s) != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, "Integrity_GetCheckList", "",
                                                 "check_list: LIST (2) OF STRING, getchecklist_error:[INTEGRITY_OK, "
                                                 "INTEGRITY_ERROR, INTEGRITY_BUSY, INTEGRITY_ABORTED, "
                                                 "INTEGRITY_TIMEOUT]",
                                                 sISCore_CbGetCheckList, s)
                      != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, "Integrity_GetVersionList", "",
                                                 "version_list: LIST (2) OF STRING, getversionlist_error:[INTEGRITY_OK, "
                                                 "INTEGRITY_ERROR, INTEGRITY_BUSY, INTEGRITY_ABORTED, "
                                                 "INTEGRITY_TIMEOUT]",
                                                 sISCore_CbGetVersionList, s)
                      != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, "Integrity_GetErrorList", "",
                                                 "error_list:LIST (1) OF STRING, geterrorlist_error:[INTEGRITY_OK, "
                                                 "INTEGRITY_ERROR, INTEGRITY_BUSY, INTEGRITY_ABORTED, "
                                                 "INTEGRITY_TIMEOUT]",
                                                 sISCore_CbGetErrorList, s)
                      != 0
               || CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, "Integrity_GetWarningList", "",
                                                 "warning_list:LIST (1) OF STRING, getwarninglist_error:[INTEGRITY_OK, "
                                                 "INTEGRITY_ERROR, INTEGRITY_BUSY, INTEGRITY_ABORTED, "
                                                 "INTEGRITY_TIMEOUT]",
                                                 sISCore_CbGetWarningList, s)
                      != 0) {
        ret = 7;
    }
    return ret;
}

int ISCore_Init(ISCore **out, void *disp, void *config, ISCoreCfg *cfg)
{
    ISCore *s = NULL;
    int ret = 0;

    if (disp == NULL) {
        ret = 1;
    } else if (out == NULL) {
        CDispatcher_SendError2Router(disp, "ISCore_Init(): invalid parameter.");
        ret = 1;
    } else if (config == NULL) {
        CDispatcher_SendError2Router(disp, "ISCore_Init(): invalid parameter.");
        ret = 1;
    } else if (cfg == NULL) {
        CDispatcher_SendError2Router(disp, "ISCore_Init(): invalid parameter.");
        ret = 1;
    } else if ((s = internStarRec_PAL_calloc(1, sizeof(ISCore))) == NULL) {
        CDispatcher_SendError2Router(disp, "ISCore_Init(): no memory available.");
        ret = 1;
    } else {
        s->cfg = cfg;
        s->mode = 0;
        s->result = 1;
        s->timing = 0;
        s->timeout = 0;
        s->data = 0;
        s->disp = disp;
        s->config = config;
        s->state = 0;
        if (ConfigMgr_GetValueIntegerElemDef(config, cfg->name, "ISCore_DoCheck", 0, 0, 1, s->cfg->doCheck,
                                             &s->cfg->doCheck)
            != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): ConfigMgr_GetValueIntegerElemDef() failed.");
            ret = 1;
        } else if (GCFParse_Init(&s->parser) != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): GCFParse_Init() failed.");
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&s->mutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else if (StarRec_PAL_MutexInit(&s->listMutex) != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): StarRec_PAL_MutexInit() failed.");
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&s->checkSema, 0) != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): StarRec_PAL_SemaInit() failed.");
            ret = 1;
        } else if (StarRec_PAL_SemaInit(&s->abortSema, 0) != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): StarRec_PAL_SemaInit() failed.");
            ret = 1;
        } else if (sISCore_RegisterCallbacks(s) != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): sISCore_RegisterCallbacks() failed.");
            ret = 1;
        } else if (StarRec_PAL_TimerInitializeTiming() != 0) {
            CDispatcher_SendError2Router(disp, "ISCore_Init(): StarRec_PAL_SemaInit() failed.");
            ret = 1;
        } else {
            s->timing = 1;
            if (StarRec_PAL_TimerInit(&s->timer, 250) != 0) {
                CDispatcher_SendError2Router(disp, "ISCore_Init(): StarRec_PAL_SemaInit() failed.");
                ret = 1;
            } else {
                *out = s;
            }
        }
    }
    if (ret != 0) {
        if (s != NULL) {
            if (s->parser != NULL) {
                GCFParse_DeInit(&s->parser);
            }
            if (s->mutex != NULL) {
                StarRec_PAL_MutexDeInit(&s->mutex);
            }
            if (s->listMutex != NULL) {
                StarRec_PAL_MutexDeInit(&s->listMutex);
            }
            if (s->checkSema != NULL) {
                StarRec_PAL_SemaDeInit(&s->checkSema);
            }
            if (s->abortSema != NULL) {
                StarRec_PAL_SemaDeInit(&s->abortSema);
            }
            if (s->timer != NULL) {
                StarRec_PAL_TimerDeInit(&s->timer);
            }
            if (s->timing == 1) {
                StarRec_PAL_TimerUninitializeTiming();
            }
            internStarRec_PAL_free(s);
        }
    }
    return ret;
}
