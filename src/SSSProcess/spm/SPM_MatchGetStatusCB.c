/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

int SPM_MatchGetStatusCB(void *data, struct GCFStruct *msg) __asm__("FUN_08072fb4");

extern char s_081459a0[], s_081459d4[], s_08145a04[];

int SPM_MatchGetStatusCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    void *matcher;

    if (spm == 0 || msg == 0)
        return 1;
    matcher = spm->matcher;
    if (matcher == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081459a0);
        return 1;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081459d4);
        return 0;
    }
    switch (SPMCheck_GetState(matcher)) {
    case 0:
        CDispatcher_SendError2Router(spm->cdispatcher, s_08145a04);
        if (BuildAndSendSimpleResp(spm->cdispatcher, 6, msg) != 1)
            return 1;
        break;
    case 1:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 1, msg) != 1)
            return 1;
        break;
    case 2:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 2, msg) != 1)
            return 1;
        break;
    case 4:
        if (BuildAndSendSimpleResp(spm->cdispatcher, SPMCheck_GetError(matcher), msg) != 1)
            return 1;
        break;
    case 3:
        if (BuildAndSendSimpleResp(spm->cdispatcher, 3, msg) != 1)
            return 1;
        break;
    }
    return 0;
}
