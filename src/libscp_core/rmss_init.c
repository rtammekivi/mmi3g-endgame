#include "scp.h"

typedef struct RmssInitParams {
    const char *config;
    const char *type;
    const char *name;
} RmssInitParams;

typedef struct RmssInitChannel RmssInitChannel;

typedef struct RmssInit {
    char a0[272];
    int rid;
    const char *name;
    RmssInitChannel *channel;
    int a284;
    int state;
    RmssInitParams *params;
    int a296;
    void *parser;
    void *config;
    StarRec_PAL_Thread thread;
    StarRec_PAL_Sema sema;
    int stop;
    int prio;
    char *path;
    int size;
    int msgMax;
} RmssInit;

struct RmssInitChannel {
    int (*setRouter)(void);
    int (*run)(void);
    int (*sendMsg)(void);
    int (*stop)(void);
    RmssInit *priv;
};

extern const char rmssFile2[] __asm__("d_00055c2c") __attribute__((visibility("hidden")));

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int SSSConfigMgr_Request(const char *name, void **c);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *out);
int ConfigMgr_GetValueString(void *c, const char *section, const char *key, const char **value, int *len);
int sRmss_ChRun(void) __asm__("FUN_0003b7a8") __attribute__((visibility("hidden")));
int sRmss_ChStop(void) __asm__("FUN_0003b63c") __attribute__((visibility("hidden")));
int sRmss_ChSetRouter(void) __asm__("FUN_0003a6d8") __attribute__((visibility("hidden")));
int sRmss_ChSendMsg(void) __asm__("FUN_0003a910") __attribute__((visibility("hidden")));
int StarRec_Rmss_DeInit(RmssInitChannel **ppChannel);
int StarRec_Rmss_Init(RmssInitChannel **ppChannel, RmssInitParams *pParams);

static __inline__ int sRmss_ConfigGetDeviceName(RmssInit *p)
{
    int ret = 0;
    const char *text = NULL;
    int len = 0;

    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ConfigGetDeviceName(): invalid parameter \"pRmss\".", rmssFile2, 1249, 1, 1);
        ret = 1;
    } else if (p->config == NULL) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetDeviceName(): invalid parameter \"pRmss->pConfigMgr\".", rmssFile2, 1255,
                     1, 1);
        ret = 1;
    } else if (p->path != NULL) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetDeviceName(): invalid parameter \"pRmss->pDeviceName\".", rmssFile2,
                     1261, 1, 1);
        ret = 1;
    } else {
        switch (ConfigMgr_GetValueString(p->config, "RmssService", "DeviceName", &text, &len)) {
        case 0:
            p->path = internStarRec_PAL_calloc(len + 1, 1);
            if (p->path == NULL) {
                CDM_ThrowMsg(&p->name, "sRmss_ConfigGetDeviceName(): no memory available.", rmssFile2, 1283, 1, 1);
                ret = 2;
            } else {
                StarRec_PAL_strncpy(p->path, text, len);
            }
            break;
        case 9:
            ret = 3;
            break;
        default:
            CDM_ThrowMsg(&p->name, "sRmss_ConfigGetDeviceName(): ConfigMgr_GetValueString() failed.", rmssFile2, 1302,
                         1, 1);
            ret = 5;
            break;
        }
    }
    return ret;
}

static __inline__ int sRmss_ConfigGetThreadPrio(RmssInit *p)
{
    int ret = 0;
    int prio = 0;

    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ConfigGetThreadPrio(): invalid parameter \"pRmss\".", rmssFile2, 1137, 1, 1);
        ret = 1;
    } else if (p->config == NULL) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetThreadPrio(): invalid parameter \"pRmss->pConfigMgr\".", rmssFile2, 1143,
                     1, 1);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(p->config, "RmssService", "ThreadPrio", 0, -3, 3, 0, &prio) != 0) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetThreadPrio(): ConfigMgr_GetValueIntegerElemDef(\"ThreadPrio\") failed.",
                     rmssFile2, 1159, 1, 1);
        ret = 5;
    } else {
        switch (prio) {
        case -3:
            p->prio = 0;
            break;
        case -2:
            p->prio = 1;
            break;
        case -1:
            p->prio = 2;
            break;
        case 0:
            p->prio = 3;
            break;
        case 1:
            p->prio = 4;
            break;
        case 2:
            p->prio = 5;
            break;
        case 3:
            p->prio = 6;
            break;
        default:
            CDM_ThrowMsg(&p->name, "sRmss_ConfigGetThreadPrio(): invalid thread priority value configured.", rmssFile2,
                         1192, 1, 1);
            ret = 5;
            break;
        }
    }
    return ret;
}

static __inline__ int sRmss_ConfigGetGeneral(RmssInit *p)
{
    int ret = 0;

    if (p == NULL) {
        CDM_ThrowMsg(NULL, "sRmss_ConfigGetGeneral(): invalid parameter \"pRmss\".", rmssFile2, 1352, 1, 1);
        ret = 1;
    } else if (p->config == NULL) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetGeneral(): invalid parameter \"(pRmss->pConfigMgr)\".", rmssFile2, 1358,
                     1, 1);
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(p->config, "RmssService", "ReadBufferSize", 0, 0, 10240, 1024,
                                                &p->size) != 0) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetGeneral(): ConfigMgr_GetValueIntegerElemDef(\"ReadBufferSize\") failed.",
                     rmssFile2, 1374, 1, 1);
        ret = 5;
    } else if (ConfigMgr_GetValueIntegerElemDef(p->config, "RmssService", "WriteBufferSize", 0, 0, 10240, 1024,
                                                &p->msgMax) != 0) {
        CDM_ThrowMsg(&p->name,
                     "sRmss_ConfigGetGeneral(): ConfigMgr_GetValueIntegerElemDef(\"WriteBufferSize\") failed.",
                     rmssFile2, 1390, 1, 1);
        ret = 5;
    } else if ((ret = sRmss_ConfigGetDeviceName(p)) != 0) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetGeneral(): sRmss_ConfigGetDeviceName(\"DeviceName\") failed.", rmssFile2,
                     1403, 1, 1);
    } else if ((ret = sRmss_ConfigGetThreadPrio(p)) != 0) {
        CDM_ThrowMsg(&p->name, "sRmss_ConfigGetGeneral(): sRecorder_ConfigGetThreadPrio(\"ThreadPrio\") failed.",
                     rmssFile2, 1415, 1, 1);
    }
    return ret;
}

int StarRec_Rmss_Init(RmssInitChannel **ppChannel, RmssInitParams *pParams)
{
    int ret = 0;
    RmssInit *p;

    if (ppChannel == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): invalid parameter \"ppChannel\".", rmssFile2, 2221, 1, 1);
        ret = 2;
    } else if (*ppChannel != NULL) {
        CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): invalid parameter \"(*ppChannel)\".", rmssFile2, 2227, 1, 1);
        ret = 2;
    } else if (pParams == NULL) {
        CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): invalid parameter \"pParams\".", rmssFile2, 2233, 1, 1);
        ret = 2;
    } else {
        *ppChannel = internStarRec_PAL_calloc(1, sizeof(RmssInitChannel));
        if (*ppChannel == NULL) {
            CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): no memory available.", rmssFile2, 2246, 1, 1);
            ret = 3;
        } else {
            p = internStarRec_PAL_calloc(1, sizeof(RmssInit));
            if (p == NULL) {
                CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): no memory available.", rmssFile2, 2259, 1, 1);
                ret = 3;
            } else {
                (*ppChannel)->priv = p;
                (*ppChannel)->run = sRmss_ChRun;
                (*ppChannel)->stop = sRmss_ChStop;
                (*ppChannel)->setRouter = sRmss_ChSetRouter;
                (*ppChannel)->sendMsg = sRmss_ChSendMsg;
                p->channel = *ppChannel;
                p->params = pParams;
                p->state = 1;
                p->stop = 0;
                p->rid = -1;
                p->name = pParams->name;
                if (SSSConfigMgr_Request(pParams->config, &p->config) != 0) {
                    CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): SSSConfigMgr_Request() failed.", rmssFile2, 2290, 1, 1);
                    ret = 4;
                } else if (sRmss_ConfigGetGeneral(p) != 0) {
                    CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): sRmss_ConfigGetGeneral() failed.", rmssFile2, 2299, 1, 1);
                    ret = 4;
                } else if (GCFParse_Init(&p->parser) != 0) {
                    CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): GCFParse_Init() failed.", rmssFile2, 2308, 1, 1);
                    ret = 4;
                } else if (StarRec_PAL_SemaInit(&p->sema, 0) != 0) {
                    CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): StarRec_PAL_SemaInit() failed.", rmssFile2, 2317, 1, 1);
                    ret = 4;
                } else if (StarRec_PAL_ThreadInit(&p->thread, p->params->name, p->prio) != 0) {
                    CDM_ThrowMsg(NULL, "StarRec_Rmss_Init(): StarRec_PAL_ThreadInit() failed.", rmssFile2, 2330, 1, 1);
                    ret = 4;
                }
            }
            if (ret != 0) {
                StarRec_Rmss_DeInit(ppChannel);
            }
        }
    }
    return ret;
}
