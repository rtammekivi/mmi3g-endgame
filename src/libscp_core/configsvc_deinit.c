#include "scp.h"

typedef struct ConfigSvc {
    void *disp;
    void *mgr;
} ConfigSvc;

int ConfigMgr_DeInit(void **c);
int CDispatcher_SendError2Router(void *d, const char *text);

int ConfigSvc_DeInit(ConfigSvc **h)
{
    int ret = 0;
    ConfigSvc *s = NULL;

    if (h == NULL) {
        ret = 1;
    } else {
        s = *h;
        if (s == NULL) {
            ret = 1;
        }
    }
    if (ret == 0) {
        if (s->mgr != NULL) {
            if (ConfigMgr_DeInit(&s->mgr) != 0) {
                CDispatcher_SendError2Router(s->disp, "ConfigSvc_DeInit(): ConfigMgr_DeInit() failed.");
                ret = 1;
            }
        }
        if (ret == 0) {
            internStarRec_PAL_free(s);
            *h = NULL;
        }
    }
    return ret;
}
