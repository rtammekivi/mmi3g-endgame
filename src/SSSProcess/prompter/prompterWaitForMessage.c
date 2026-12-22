/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterWaitForMessage(struct PromptInst *inst, unsigned int *id) __asm__("FUN_080560bc");

extern char s_08120da4[], s_08120de8[], s_08120e1c[];

int prompterWaitForMessage(struct PromptInst *inst, unsigned int *id)
{
    int ret = 1;
    struct PrompterMsg *msg = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->queue == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08120da4);
        ret = 6;
    } else if (id == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08120de8);
        ret = 6;
    } else {
        if (MsgQueue_ReceiveMsg(inst->queue, &msg) != 0) {
            ret = 9;
            CDispatcher_SendError2Router(inst->cdispatcher, s_08120e1c);
        }
        *id = msg->id;
        internStarRec_PAL_free(msg);
        msg = 0;
    }
    return ret;
}
