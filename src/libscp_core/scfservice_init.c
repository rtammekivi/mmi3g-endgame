#include "scp.h"

typedef struct ScfCfg {
    const char *name;
} ScfCfg;

typedef struct SCFService {
    void *disp;
    ScfCfg *cfg;
    void *files;
    int stringListSize;
    int errorStrictness;
} SCFService;

typedef struct ScfCallback {
    const char *name;
    const char *params;
    const char *results;
    int (*cb)(void *arg, void *msg);
} ScfCallback;

extern const ScfCallback scfCallbacks[] __asm__("d_00059c88") __attribute__((visibility("hidden")));

int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_AddCtrlMsgListener(void *d, const char *name, int type, void *cb, void *arg);
int CDispatcher_AddCallMsgListener(void *d, const char *name, const char *call, const char *params,
                                   const char *results, void *cb, void *arg);
int ConfigMgr_GetValueIntegerElemDef(void *c, const char *section, const char *key, int index, int min, int max,
                                     int def, int *out);
int StarRec_LL_init(void *ll);
int sSCFService_CtrlResetCb(void *arg) __asm__("FUN_0002b204") __attribute__((visibility("hidden")));

static __inline__ int sSCFService_CheckDefValues(SCFService *s, void *config)
{
    int ret = 0;

    if (s == NULL || (config == NULL) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_CheckDefValues(): invalid parameter.");
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, s->cfg->name, "StringListSize", 0, 1, 1000, 30,
                                                &s->stringListSize) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_CheckDefValues(): ConfigMgr_GetValueIntegerElemDef("
                                              "stringListSize) failed.");
        ret = 1;
    } else if (ConfigMgr_GetValueIntegerElemDef(config, s->cfg->name, "SetSCFErrorStrictness", 0, 0, 1, 0,
                                                &s->errorStrictness) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_CheckDefValues(): ConfigMgr_GetValueIntegerElemDef("
                                              "errorStrictness) failed.");
        ret = 1;
    }
    return ret;
}

static __inline__ int sSCFService_RegisterCallbacks(SCFService *s)
{
    int ret = 0;
    const ScfCallback *e;

    if (CDispatcher_AddCtrlMsgListener(s->disp, s->cfg->name, 12, sSCFService_CtrlResetCb, s) != 0) {
        CDispatcher_SendError2Router(s->disp, "sSCFService_RegisterCallbacks(): CDispatcher_AddCtrlMsgListener() "
                                              "failed.");
        ret = 1;
    } else {
        for (e = scfCallbacks; e->name != NULL && ret == 0; e++) {
            if (CDispatcher_AddCallMsgListener(s->disp, s->cfg->name, e->name, e->params, e->results, e->cb, s) != 0) {
                CDispatcher_SendError2Router(s->disp, "sSCFService_RegisterCallbacks(): "
                                                      "CDispatcher_AddCallMsgListener() failed.");
                ret = 1;
            }
        }
    }
    return ret;
}

int SCFService_Init(SCFService **out, void *disp, void *config, ScfCfg *cfg)
{
    int ret = 0;
    SCFService *s;

    if (out == NULL || disp == NULL || config == NULL || cfg == NULL) {
        ret = 1;
    } else {
        s = internStarRec_PAL_calloc(1, sizeof(SCFService));
        if (s == NULL) {
            CDispatcher_SendError2Router(disp, "SCFService_Init(): no memory available.");
            ret = 1;
        } else {
            s->disp = disp;
            s->cfg = cfg;
            s->files = NULL;
            if (sSCFService_CheckDefValues(s, config) != 0) {
                CDispatcher_SendError2Router(disp, "SCFService_Init(): sSCFService_CheckDefValues() failed.");
                internStarRec_PAL_free(s);
                ret = 1;
            }
            if (sSCFService_RegisterCallbacks(s) != 0) {
                CDispatcher_SendError2Router(disp, "SCFService_Init(): sSCFService_RegisterCallbacks() failed.");
                internStarRec_PAL_free(s);
                ret = 1;
            } else if (StarRec_LL_init(&s->files) != 0) {
                CDispatcher_SendError2Router(disp, "SCFService_Init(): StarRec_LL_init() failed.");
                internStarRec_PAL_free(s);
                ret = 1;
            } else {
                *out = s;
            }
        }
    }
    return ret;
}
