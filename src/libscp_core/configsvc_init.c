#include "scp.h"

typedef struct ConfigSvc {
    void *disp;
    void *mgr;
    const char **name;
} ConfigSvc;

typedef struct ConfigSvcCall {
    const char *call;
    const char *params;
    void *cb;
    void *arg;
} ConfigSvcCall;

extern ConfigSvcCall configSvcCalls[] __asm__("d_00059bb4") __attribute__((visibility("hidden")));

int ConfigMgr_Init(void **c);
int ConfigMgr_DeInit(void **c);
int CDispatcher_SendError2Router(void *d, const char *text);
int CDispatcher_AddCallMsgListener(void *d, const char *name, const char *call, const char *params, void *cb,
                                   void *arg, void *user);
int ConfigSvc_Init(ConfigSvc **h, void *disp, void *cfg, const char **name);

static __inline__ int ConfigSvc_RegisterCallbacks(ConfigSvc *s)
{
    int ret = 0;
    ConfigSvcCall *c;

    if (s == NULL) {
        ret = 1;
    } else {
        for (c = configSvcCalls; c->call != NULL && ret == 0; c++) {
            if (CDispatcher_AddCallMsgListener(s->disp, *s->name, c->call, c->params, c->cb, c->arg, s) != 0) {
                CDispatcher_SendError2Router(
                    s->disp, "ConfigSvc_RegisterCallbacks(): CDispatcher_AddCallMsgListener() failed.");
                ret = 1;
            }
        }
    }
    return ret;
}

int ConfigSvc_Init(ConfigSvc **h, void *disp, void *cfg, const char **name)
{
    int ret = 0;
    ConfigSvc *s = NULL;

    if (h == NULL || disp == NULL || cfg == NULL || name == NULL) {
        ret = 1;
    } else {
        s = internStarRec_PAL_calloc(1, 12);
        if (s == NULL) {
            CDispatcher_SendError2Router(disp, "ConfigSvc_Init(): no memory available.");
            ret = 1;
        } else {
            s->disp = disp;
            s->name = name;
            if (ConfigMgr_Init(&s->mgr) != 0) {
                CDispatcher_SendError2Router(disp, "ConfigSvc_Init(): ConfigMgr_Init() failed.");
                ret = 1;
            }
        }
    }
    if (ret == 0) {
        if (ConfigSvc_RegisterCallbacks(s) != 0) {
            CDispatcher_SendError2Router(disp, "ConfigSvc_Init(): ConfigSvc_RegisterCallbacks() failed.");
            ret = 1;
        } else {
            *h = s;
        }
    }
    if (ret != 0) {
        if (s != NULL) {
            if (s->mgr != NULL) {
                ConfigMgr_DeInit(&s->mgr);
            }
            internStarRec_PAL_free(s);
        }
    }
    return ret;
}
