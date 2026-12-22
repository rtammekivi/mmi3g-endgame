/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetAMXMode4DomainName(struct PromptInst *inst, const char *domain, char **mode) __asm__("FUN_08054970");

extern char s_0811d6a8[], s_0811d6e8[], s_0811d744[], s_0811d788[], s_0811d7cc[], s_0811d810[], s_0811d860[];

int prompterGetAMXMode4DomainName(struct PromptInst *inst, const char *domain, char **mode)
{
    struct PromptDomain *elem = 0;
    unsigned int size = 0;
    unsigned int i = 0;
    int ret = 1;

    if (inst == 0 || inst->cdispatcher == 0) {
        ret = 6;
    } else if (domain == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811d6a8);
        ret = 6;
    } else if (inst->domains == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811d6e8);
        ret = 6;
    } else if (mode == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811d744);
        ret = 6;
    } else if (*mode != 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811d788);
        ret = 6;
    } else if (StarRec_DynArray_GetSize(inst->domains, &size) != 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811d7cc);
        ret = 9;
    } else if (size == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0811d810);
        ret = 9;
    } else {
        while (size > i) {
            if (StarRec_DynArray_Get(inst->domains, i, &elem) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811d860);
                i = size;
                ret = 9;
            } else {
                i++;
                if (StarRec_PAL_strcmp(elem->name, domain) == 0) {
                    i = size;
                    *mode = elem->mode;
                }
            }
        }
    }
    return ret;
}
