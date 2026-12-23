#include "scp.h"

typedef struct SrvIf {
    int (*open)(void **handle, void *arg);
    int (*stop)(void *arg);
    int a8;
    void *arg;
} SrvIf;

typedef struct SrvCfg {
    const char *configFile;
    const char **names;
    SrvIf *sub;
} SrvCfg;

typedef struct SrvD {
    StarRec_PAL_Thread readThread;
    int reading;
    void *channels;
    StarRec_PAL_Mutex mutex;
    void *parser;
    StarRec_PAL_Sema readSema;
    void *router;
    void *sub;
    SrvCfg *cfg;
    StarRec_PAL_Thread workThread;
    int working;
    StarRec_PAL_Sema workSema;
    StarRec_PAL_Mutex jobMutex;
    void *jobs;
    int stopped;
    unsigned char *param;
    int waitRegf;
} SrvD;

typedef struct SrvObj {
    void *setRouter;
    void *run;
    void *sendMsg;
    void *stop;
    SrvD *d;
    SrvD data;
} SrvObj;

int SpeechApiServer_SetRouter(SrvObj *s, void *router);
int SpeechApiServer_Run(SrvObj *s);
int SpeechApiServer_SendMsg(SrvObj *s, void *msg);
int SpeechApiServer_Stop(SrvObj *s);
int sSpeechApiServer_Free(SrvObj **pp);
int sSpeechApiServer_WorkThread(void *arg) __asm__("FUN_00037818") __attribute__((visibility("hidden")));
int sSpeechApiServer_ReadThread(void *arg) __asm__("FUN_00037980") __attribute__((visibility("hidden")));
int ConfigMgr_Init(void **mgr);
int ConfigMgr_DeInit(void **mgr);
unsigned int ConfigMgr_LoadFile(void *mgr, const char *section, const char *file);
unsigned int ConfigMgr_GetValueString(void *mgr, const char *section, const char *key, unsigned char **value,
                                      unsigned int *len);

int SpeechApiServer_Init(SrvObj **out, SrvCfg *cfg)
{
    int ret = 0;
    SrvObj *obj = NULL;
    void *mgr = NULL;
    unsigned char *value = NULL;
    unsigned int len = 0;
    SrvD *d;
    unsigned int rc;

    if (out == NULL || cfg == NULL) {
        return 2;
    }
    obj = internStarRec_PAL_calloc(1, sizeof(SrvObj));
    if (obj == NULL) {
        return 3;
    }
    obj->run = SpeechApiServer_Run;
    obj->sendMsg = SpeechApiServer_SendMsg;
    obj->stop = SpeechApiServer_Stop;
    obj->setRouter = SpeechApiServer_SetRouter;
    obj->d = &obj->data;
    d = obj->d;
    d->readThread = NULL;
    d->cfg = cfg;
    d->reading = 0;
    d->channels = NULL;
    d->mutex = NULL;
    d->readSema = NULL;
    d->workThread = NULL;
    d->workSema = NULL;
    d->jobMutex = NULL;
    d->jobs = NULL;
    d->working = 0;
    d->waitRegf = 1;
    d->stopped = 0;
    if (StarRec_PAL_MutexInit(&d->jobMutex) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_SemaInit(&d->workSema, 0) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_MutexInit(&d->mutex) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_SemaInit(&d->readSema, 0) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (GCFParse_Init(&d->parser) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_ThreadInit(&d->readThread, "speechApiServerReadThread", 3) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_ThreadCreate(d->readThread, sSpeechApiServer_ReadThread, obj) != 0) {
        StarRec_PAL_ThreadDeInit(&d->readThread);
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_ThreadInit(&d->workThread, "speechApiServerWorkThread", 3) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (StarRec_PAL_ThreadCreate(d->workThread, sSpeechApiServer_WorkThread, obj) != 0) {
        StarRec_PAL_ThreadDeInit(&d->workThread);
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (d->cfg == NULL || d->cfg->sub == NULL || d->cfg->sub->open == NULL || d->cfg->sub->arg == NULL ||
        d->cfg->sub->stop == NULL) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (ConfigMgr_Init(&mgr) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    rc = ConfigMgr_LoadFile(mgr, NULL, d->cfg->configFile);
    switch (rc) {
    case 5:
    case 9:
        d->param = NULL;
        break;
    case 0:
        rc = ConfigMgr_GetValueString(mgr, d->cfg->configFile, "PARAM", &value, &len);
        switch (rc) {
        case 0:
            d->param = internStarRec_PAL_calloc(1, len + 1);
            StarRec_PAL_memcpy(d->param, value, len);
            d->param[len] = 0;
            break;
        case 9:
            d->param = NULL;
            break;
        default:
            return 4;
        }
        rc = ConfigMgr_GetValueString(mgr, d->cfg->configFile, "WAIT_REGF_OK_EVENT", &value, &len);
        if (rc != 0 && rc != 9) {
            return 4;
        }
        if (StarRec_PAL_strlen("TRUE") == len && rc == 0) {
            unsigned int i;
            int equal;

            for (i = 0, equal = 1; i < len && equal == 1; i++) {
                if ("TRUE"[i] != value[i]) {
                    equal = 0;
                }
            }
            if (equal == 1) {
                d->waitRegf = 0;
            } else {
                d->waitRegf = 1;
            }
        } else {
            d->waitRegf = 1;
        }
        break;
    default:
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    rc = ConfigMgr_DeInit(&mgr);
    if (rc != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    if (d->cfg->sub->open(&d->sub, d->cfg->sub->arg) != 0) {
        sSpeechApiServer_Free(&obj);
        return 4;
    }
    *out = obj;
    return ret;
}
