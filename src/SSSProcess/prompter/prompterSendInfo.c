/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSendInfo(struct PromptInst *inst, const char *func, const char *text) __asm__("FUN_080548b8");

extern char s_0811d6a0[];

int prompterSendInfo(struct PromptInst *inst, const char *func, const char *text)
{
    int ret = 1;
    dynstring_t *str = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (func == 0) {
        ret = 6;
    } else if (text == 0) {
        ret = 6;
    } else if (dynstring_init(&str) != 0) {
        ret = 9;
    } else {
        if (inst->name != 0) {
            if (dynstring_append(str, s_0811d6a0, inst->name) != 0)
                ret = 9;
        }
        if (ret == 1) {
            if (dynstring_append(str, func) != 0 || dynstring_append(str, text) != 0)
                ret = 9;
            else
                CDispatcher_SendInfo2Router(inst->cdispatcher, str->str);
        }
        dynstring_deInit(&str);
    }
    return ret;
}
