#include "scp.h"

typedef struct CiName {
    const char *config;
    const char *name;
} CiName;

typedef struct CiRouter {
    void *rif;
    void *parser;
    int a8;
    MsgQueue *queue;
    StarRec_PAL_Thread thread;
    int a14;
    CiName *ident;
    int state;
} CiRouter;

typedef struct CiChannel {
    int (*setCb)(void);
    int (*run)(void);
    int (*sendMsg)(void);
    int (*stop)(void);
    CiRouter *d;
} CiChannel;

int SSSConfigMgr_Request(const char *name, void **c);
int SSSConfigMgr_Free(void **c);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *value);
int sCDChannel_SetCb(void) __asm__("FUN_00011b0c") __attribute__((visibility("hidden")));
int sCDChannel_Run(void) __asm__("FUN_00011b44") __attribute__((visibility("hidden")));
int sCDChannel_SendMsg(void) __asm__("FUN_00011c20") __attribute__((visibility("hidden")));
int sCDChannel_Stop(void) __asm__("FUN_00011c94") __attribute__((visibility("hidden")));
int CDChannel_Init(CiChannel **pchan, CiName *ident);

int CDChannel_Init(CiChannel **pchan, CiName *ident)
{
    int ret = 0;
    void *cfg = NULL;
    int size = 0;
    CiRouter *d;

    if (pchan == NULL || ident == NULL) {
        ret = 2;
    } else {
        *pchan = NULL;
        d = internStarRec_PAL_calloc(1, sizeof(CiRouter));
        if (d == NULL) {
            ret = 3;
        } else {
            d->ident = ident;
            d->state = 0;
            d->a14 = 0;
            if (SSSConfigMgr_Request(ident->config, &cfg) != 0) {
                ret = 4;
            } else if (ConfigMgr_GetValueIntegerElemDef(cfg, d->ident->name, "ChannelQueueSize", 0, 10, 1000, 10,
                                                        &size) != 0) {
                ret = 4;
            } else if (MsgQueue_Init(&d->queue, size) != 0) {
                ret = 4;
            } else if (GCFParse_Init(&d->parser) != 0) {
                ret = 4;
            } else if (StarRec_PAL_ThreadInit(&d->thread, d->ident->name, 3) != 0) {
                ret = 4;
            } else {
                *pchan = internStarRec_PAL_malloc(sizeof(CiChannel));
                if (*pchan == NULL) {
                    ret = 3;
                } else {
                    (*pchan)->d = d;
                    (*pchan)->setCb = sCDChannel_SetCb;
                    (*pchan)->run = sCDChannel_Run;
                    (*pchan)->sendMsg = sCDChannel_SendMsg;
                    (*pchan)->stop = sCDChannel_Stop;
                }
            }
        }
        if (cfg != NULL) {
            if (SSSConfigMgr_Free(&cfg) != 0) {
                ret = 4;
            }
        }
        if (ret != 0) {
            if (d != NULL) {
                if (d->parser != NULL) {
                    GCFParse_DeInit(&d->parser);
                }
                if (d->queue != NULL) {
                    MsgQueue_DeInit(&d->queue);
                }
                if (d->thread != NULL) {
                    StarRec_PAL_ThreadDeInit(&d->thread);
                }
                internStarRec_PAL_free(d);
            }
            if (*pchan != NULL) {
                internStarRec_PAL_free(*pchan);
                *pchan = NULL;
            }
        }
    }
    return ret;
}
