/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **out,
                                char **name) __asm__("FUN_080545d0");

extern char s_0811d0bc[], s_0811d118[], s_0811d158[], s_0811d19c[], s_0811d1e0[], s_0811d224[], s_0811d268[],
    s_0811d2a4[], s_0811d2e8[], s_0811d324[], s_0811d364[], s_0811d3a0[], s_0811d3e4[], s_0811d430[], s_0811d470[];

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **out, char **name)
{
    int ret = 1;
    struct PromptInst *inst = 0;
    struct PromptDomain *elem = 0;
    unsigned int size = 0;
    unsigned int i = 0;
    int empty = 0;
    int found = 0;
    int r;

    if (comp == 0 || comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->instances == 0) {
        ret = 6;
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d0bc);
    } else if (domain == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d118);
        ret = 6;
    } else if (out == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d158);
        ret = 6;
    } else if (*out != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d19c);
        ret = 6;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d1e0);
        ret = 6;
    } else if (*name != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d224);
        ret = 6;
    } else if (StarRec_LL_isEmpty(comp->instances, &empty) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d268);
        ret = 9;
    } else if (empty == 1) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d2a4);
        ret = 9;
    } else if (StarRec_LL_getFirst(comp->instances, &inst) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d2e8);
        ret = 9;
    } else if (inst == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d324);
        ret = 9;
    } else {
        while (inst != 0) {
            if (inst->domains == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811d364);
                ret = 9;
                inst = 0;
            } else if (StarRec_DynArray_GetSize(inst->domains, &size) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811d3a0);
                ret = 9;
                inst = 0;
            } else if (size == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0811d3e4);
                ret = 9;
                inst = 0;
            } else {
                i = 0;
                while (size > i) {
                    if (StarRec_DynArray_Get(inst->domains, i, &elem) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d430);
                        ret = 9;
                        i = size;
                        inst = 0;
                    } else {
                        i++;
                        if (StarRec_PAL_strcmp(elem->name, domain) == 0) {
                            found = 1;
                            *out = inst;
                            *name = elem->name;
                            i = size;
                            inst = 0;
                        }
                    }
                }
                if (found == 0 && ret == 1) {
                    inst = 0;
                    r = StarRec_LL_getNext(comp->instances, &inst);
                    if (r != 0 && r != 3) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0811d470);
                        ret = 9;
                        inst = 0;
                    }
                }
            }
        }
    }
    return ret;
}
