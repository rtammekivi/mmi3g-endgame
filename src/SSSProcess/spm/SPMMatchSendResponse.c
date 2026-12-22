/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "match.h"

int SPMMatchCreateMsgFromGCFStruct(struct GCFStruct *gcf, void **msg) __asm__("FUN_0807f968");
int SPMMatchSendResponse(struct SPMMatcher *matcher, struct GCFStruct *resp) __asm__("FUN_0807f994");

extern char s_08149e30[], s_08149e70[];

int SPMMatchSendResponse(struct SPMMatcher *matcher, struct GCFStruct *resp)
{
    void *msg = 0;
    int ret = 1;

    if (matcher == 0 || resp == 0) {
        ret = 0;
    } else {
        if (SPMMatchCreateMsgFromGCFStruct(resp, &msg) != 1) {
            CDispatcher_SendError2Router(matcher->cdispatcher, s_08149e30);
            ret = 0;
        } else if (CDispatcher_SendMsg2Router(matcher->cdispatcher, msg) != 0) {
            CDispatcher_SendError2Router(matcher->cdispatcher, s_08149e70);
            ret = 0;
        }
        if (msg != 0)
            internStarRec_PAL_free(msg);
    }
    return ret;
}
