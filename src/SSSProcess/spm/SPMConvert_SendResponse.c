/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPMConvert_854(void *gcf, void **msg) __asm__("FUN_080782e8");
int SPMConvert_SendResponse(void **cdispatcher, struct GCFStruct *resp) __asm__("FUN_08078314");

extern char s_08148920[], s_08148960[];

int SPMConvert_SendResponse(void **cdispatcher, struct GCFStruct *resp)
{
    void *msg = 0;
    int ret = 1;

    if (cdispatcher == 0 || resp == 0) {
        ret = 0;
    } else {
        if (SPMConvert_854(resp, &msg) != 1) {
            CDispatcher_SendError2Router(*cdispatcher, s_08148920);
            ret = 0;
        } else if (CDispatcher_SendMsg2Router(*cdispatcher, msg) != 0) {
            CDispatcher_SendError2Router(*cdispatcher, s_08148960);
            ret = 0;
        }
        if (msg != 0)
            internStarRec_PAL_free(msg);
    }
    return ret;
}
