/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSendPrompterMessage(struct PromptInst *inst, unsigned int id) __asm__("FUN_08053e3c");

extern char s_0811c638[], s_0811c680[], s_0811c6b8[], s_0811c6f0[];

int prompterSendPrompterMessage(struct PromptInst *inst, unsigned int id)
{
    int ret = 1;
    struct PrompterMsg *msg;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (inst->queue == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811c638);
        ret = 6;
    } else {
        switch (id) {
        case 1:
        case 7:
        case 8:
        case 9:
            msg = internStarRec_PAL_calloc(1, sizeof(struct PrompterMsg));
            if (msg == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811c680);
                ret = 7;
            } else {
                msg->id = id;
                if (MsgQueue_SendMsg(inst->queue, msg, 256) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811c6b8);
                    ret = 9;
                }
            }
            break;
        default:
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811c6f0);
            ret = 6;
            break;
        }
    }
    return ret;
}
