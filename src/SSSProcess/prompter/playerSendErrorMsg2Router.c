/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "player.h"

int playerSendErrorMsg2Router(struct PromptInst *inst, const char *first, const char *second) __asm__("FUN_08061880");

extern char s_081318e0[], s_08131928[], s_08131970[], s_081319b0[];

int playerSendErrorMsg2Router(struct PromptInst *inst, const char *first, const char *second)
{
    dynstring_t *ds = 0;
    int ret = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 1;
    } else if (first == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_081318e0);
        ret = 1;
    } else if (second == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_08131928);
        ret = 1;
    } else if (dynstring_init(&ds) != 0) {
        ret = 4;
        CDispatcher_SendError2Router(inst->cdispatcher, s_08131970);
    } else {
        if (dynstring_append(ds, first) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081319b0);
            ret = 4;
        } else if (dynstring_append(ds, second) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_081319b0);
            ret = 4;
        } else {
            CDispatcher_SendError2Router(inst->cdispatcher, ds->str);
        }
        dynstring_deInit(&ds);
    }
    return ret;
}
