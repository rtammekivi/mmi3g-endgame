#include "cdchannel.h"

typedef struct GCFChannelData {
    int a0;
    void *channel;
    CDRouterIf *router;
} GCFChannelData;

static const char kData[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): invalid parameter \"pChannelData\".";
const char gcfToolsFile[] __attribute__((aligned(4), visibility("hidden"))) =
    "sss/SW/gcfrouter/gcfchannel_tools.c";
static const char kChannel[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): invalid parameter \"pChannelData->pChannel\".";
static const char kRouter[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): invalid parameter \"pChannelData->pRouter\".";
static const char kMsg[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): invalid parameter \"pGcfMsg\".";
static const char kMsgText[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): invalid parameter \"(*pGcfMsg)\".";
static const char kRequest[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): sGCFRouter_RequestMsgBufferCB() failed.";
static const char kRoute[] __attribute__((aligned(4))) =
    "sGCFChannel_SendMsg2Router(): pRouter->fpRouteMsg() failed.";

void CDM_ThrowMsg(void *m, const char *text, const char *file, int line, int type, int ret);
int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg) __asm__("FUN_0000c9fc");

int sGCFChannel_SendMsg2Router(GCFChannelData *cd, const char *msg)
{
    int ret = 0;
    char *buf = NULL;
    CDRouterIf *r;

    if (cd == NULL) {
        CDM_ThrowMsg(NULL, kData,
                     gcfToolsFile, 124, 1, 1);
        ret = 2;
    } else if (cd->channel == NULL) {
        CDM_ThrowMsg(NULL, kChannel,
                     gcfToolsFile, 130, 1, 1);
        ret = 2;
    } else if ((r = cd->router) == NULL) {
        CDM_ThrowMsg(NULL, kRouter,
                     gcfToolsFile, 136, 1, 1);
        ret = 2;
    } else if (msg == NULL) {
        CDM_ThrowMsg(cd, kMsg,
                     gcfToolsFile, 142, 1, 1);
        ret = 2;
    } else if (*msg == 0) {
        CDM_ThrowMsg(cd, kMsgText,
                     gcfToolsFile, 148, 1, 1);
        ret = 2;
    } else if (r->requestBuf(r, StarRec_PAL_strlen(msg), (void **)&buf) != 0) {
        CDM_ThrowMsg(cd, kRequest,
                     gcfToolsFile, 160, 1, 1);
        ret = 4;
    } else {
        StarRec_PAL_strcpy(buf, msg);
        if (cd->router->route(cd->router, cd->channel, buf, 256) != 0) {
            CDM_ThrowMsg(cd, kRoute,
                         gcfToolsFile, 175, 1, 1);
            ret = 4;
        }
        if (ret != 0 && buf != NULL)
            cd->router->releaseBuf(cd->router, buf);
    }
    return ret;
}
