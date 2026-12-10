#include "cdchannel.h"

typedef struct GCFChannelData {
    int a0;
    void *channel;
    CDRouterIf *router;
} GCFChannelData;

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg) __asm__("FUN_0000c9fc");

int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg)
{
    int ret = 0;
    char *buf = NULL;
    CDRouterIf *r;

    if (cd == NULL) {
        CDM_ThrowMsg(NULL, "sGCFChannel_SendMsg2Router(): invalid parameter \"pChannelData\".",
                     "sss/SW/gcfrouter/gcfchannel_tools.c", 124, 1, 1);
        ret = 2;
    } else if (cd->channel == NULL) {
        CDM_ThrowMsg(NULL, "sGCFChannel_SendMsg2Router(): invalid parameter \"pChannelData->pChannel\".",
                     "sss/SW/gcfrouter/gcfchannel_tools.c", 130, 1, 1);
        ret = 2;
    } else if ((r = cd->router) == NULL) {
        CDM_ThrowMsg(NULL, "sGCFChannel_SendMsg2Router(): invalid parameter \"pChannelData->pRouter\".",
                     "sss/SW/gcfrouter/gcfchannel_tools.c", 136, 1, 1);
        ret = 2;
    } else if (msg == NULL) {
        CDM_ThrowMsg(cd, "sGCFChannel_SendMsg2Router(): invalid parameter \"pGcfMsg\".",
                     "sss/SW/gcfrouter/gcfchannel_tools.c", 142, 1, 1);
        ret = 2;
    } else if (*msg == 0) {
        CDM_ThrowMsg(cd, "sGCFChannel_SendMsg2Router(): invalid parameter \"(*pGcfMsg)\".",
                     "sss/SW/gcfrouter/gcfchannel_tools.c", 148, 1, 1);
        ret = 2;
    } else if (r->requestBuf(r, StarRec_PAL_strlen(msg), (void **)&buf) != 0) {
        CDM_ThrowMsg(cd, "sGCFChannel_SendMsg2Router(): sGCFRouter_RequestMsgBufferCB() failed.",
                     "sss/SW/gcfrouter/gcfchannel_tools.c", 160, 1, 1);
        ret = 4;
    } else {
        StarRec_PAL_strcpy(buf, msg);
        if (cd->router->route(cd->router, cd->channel, buf, 256) != 0) {
            CDM_ThrowMsg(cd, "sGCFChannel_SendMsg2Router(): pRouter->fpRouteMsg() failed.",
                         "sss/SW/gcfrouter/gcfchannel_tools.c", 175, 1, 1);
            ret = 4;
        }
        if (ret != 0 && buf != NULL)
            cd->router->releaseBuf(cd->router, buf);
    }
    return ret;
}
