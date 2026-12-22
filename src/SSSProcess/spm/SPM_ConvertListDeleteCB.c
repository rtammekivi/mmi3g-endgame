/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

extern char s_081443b8[];
int SPM_MatchSCLDelete(void *matcher, const char *name) __asm__("FUN_08081048");
int SPM_ConvertListDeleteCB(struct SPM *spm, struct GCFStruct *msg) __asm__("FUN_08073a6c");

extern char s_081448a0[], s_081463bc[], s_08146424[], s_08146458[], s_0814649c[], s_081464d4[];

int SPM_ConvertListDeleteCB(struct SPM *spm, struct GCFStruct *msg)
{
    const char *name = 0;
    int ret = 0;
    int status;

    if (spm == 0 || msg == 0)
        return 1;
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146424);
        return 0;
    }
    if (GCFStruct_GetString(msg, s_081448a0, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146458);
        status = 6;
    } else if (StarRec_PAL_strcmp(s_081443b8, name) == 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_081463bc);
        status = 4;
    } else {
        status = SPM_MatchSCLDelete(spm->matcher, name);
        if (status != 1) {
            CDispatcher_SendError2Router(spm->cdispatcher, s_0814649c);
        }
    }
    if (BuildAndSendSimpleResp(spm->cdispatcher, status, msg) != 1) {
        ret = 1;
        CDispatcher_SendError2Router(spm->cdispatcher, s_081464d4);
    }
    return ret;
}
