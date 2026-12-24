#include "scp.h"

typedef struct CDInitSvc {
    const char *name;
    int a4;
    int a8;
} CDInitSvc;

typedef struct CDInitSvcs {
    const char *name;
    const char *section;
    CDInitSvc *table;
} CDInitSvcs;

typedef struct CDInit {
    void *channel;
    void *config;
    CDInitSvcs *svcs;
    void *arg;
    void *a16;
    int a20;
    int a24;
    void *a28;
    int registerParams;
} CDInit;

void *internStarRec_PAL_calloc(unsigned int n, unsigned int size);
void internStarRec_PAL_free(void *p);
int StarRec_PAL_strncmp(const char *a, const char *b, unsigned int n);
int SSSConfigMgr_Request(const char *name, void **c);
int SSSConfigMgr_Free(void **c);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int ConfigMgr_GetValueStringElem(void *c, const char *section, const char *key, int index, const char **value,
                                 unsigned int *len);
int CDChannel_SendError2Router(void *chan, const char *text);
int sCDispatcher_SvcCompInit(CDInit *d, CDInitSvc *svc, void *config) __asm__("FUN_00012b20");
int sCDispatcher_DeInitServices(CDInit *d) __asm__("FUN_00012868");
int CDispatcher_Init(CDInit **out, void *channel, CDInitSvcs *svcs, void *arg);

static inline int sCDispatcher_InitServices(CDInit *d)
{
    CDInitSvcs *svcs;
    CDInitSvc *svc = NULL;
    const char *name = NULL;
    unsigned int len = 0;
    int all = 0;
    int reg = 0;
    int rc;
    int i;

    if (d->svcs == NULL) {
        return 2;
    }
    svcs = d->svcs;
    rc = SSSConfigMgr_Request(svcs->name, &d->config);
    if (rc != 0) {
        CDChannel_SendError2Router(d->channel, "sCDispatcher_InitServices(): SSSConfigMgr_Request() failed.");
        return 4;
    } else if (ConfigMgr_GetValueIntegerElemDef(d->config, "GCFCDChannel", "RegisterGCFParams", 0, 0, 1, 0, &reg) !=
               0) {
        CDChannel_SendError2Router(d->channel,
                                   "sCDispatcher_InitServices(): ConfigMgr_GetValueIntegerElemDef() failed.");
        SSSConfigMgr_Free(&d->config);
        return 4;
    } else {
        d->registerParams = reg == 1;
        rc = ConfigMgr_GetValueStringElem(d->config, svcs->section, "SvcNameList", 0, &name, &len);
        switch (rc) {
        case 0:
            all = 1;
            break;
        case 9:
            break;
        default:
            CDChannel_SendError2Router(d->channel,
                                       "sCDispatcher_InitServices(): ConfigMgr_GetValueStringElem() failed.");
            SSSConfigMgr_Free(&d->config);
            return 4;
        }
        for (svc = svcs->table; svc != NULL && svc->name != NULL; svc++) {
            if (all) {
                i = 0;
                do {
                    rc = ConfigMgr_GetValueStringElem(d->config, svcs->section, "SvcNameList", i, &name, &len);
                    switch (rc) {
                    case 0:
                        if (len == StarRec_PAL_strlen(svc->name) && StarRec_PAL_strncmp(svc->name, name, len) == 0) {
                            if (sCDispatcher_SvcCompInit(d, svc, d->config) != 0) {
                                CDChannel_SendError2Router(
                                    d->channel, "sCDispatcher_InitServices(): CDChannel_SvcCompInit() failed.");
                                SSSConfigMgr_Free(&d->config);
                                return 4;
                            }
                            rc = 9;
                        }
                        break;
                    case 9:
                        break;
                    default:
                        CDChannel_SendError2Router(
                            d->channel, "sCDispatcher_InitServices(): ConfigMgr_GetValueStringElem() failed.");
                        SSSConfigMgr_Free(&d->config);
                        return 4;
                    }
                    i++;
                } while (rc != 9);
            } else if (sCDispatcher_SvcCompInit(d, svc, d->config) != 0) {
                CDChannel_SendError2Router(d->channel, "sCDispatcher_InitServices(): CDChannel_SvcCompInit() failed.");
                SSSConfigMgr_Free(&d->config);
                return 4;
            }
        }
    }
    return 0;
}

int CDispatcher_Init(CDInit **out, void *channel, CDInitSvcs *svcs, void *arg)
{
    CDInit *d;

    if (out == NULL || channel == NULL || svcs == NULL || arg == NULL) {
        return 2;
    }
    d = internStarRec_PAL_calloc(1, sizeof(CDInit));
    *out = d;
    if (d == NULL) {
        return 5;
    }
    d->registerParams = 0;
    d->channel = channel;
    d->arg = arg;
    d->svcs = svcs;
    d->a16 = 0;
    d->a28 = 0;
    if (sCDispatcher_InitServices(d) != 0) {
        CDChannel_SendError2Router(channel, "CDispatcher_Init(): CDChannel_InitServices() failed.");
        sCDispatcher_DeInitServices(*out);
        internStarRec_PAL_free(*out);
        *out = NULL;
        return 4;
    }
    return 0;
}
