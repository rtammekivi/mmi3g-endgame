/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

struct PromptDomain *prompterGetPreProcDataDomainArrayElem(struct PromptInst *inst,
                                                           const char *domain) __asm__("FUN_080547d4");

extern char s_0811d4bc[], s_0811d520[], s_0811d564[], s_0811d5b0[], s_0811d608[], s_0811d650[];

struct PromptDomain *prompterGetPreProcDataDomainArrayElem(struct PromptInst *inst, const char *domain)
{
    struct PromptDomain *elem = 0;
    unsigned int i = 0;
    unsigned int size = 0;
    int found = 0;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (inst->domains == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d4bc);
        } else if (domain == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d520);
        } else if (StarRec_DynArray_GetSize(inst->domains, &size) != 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d564);
        } else if (size == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d5b0);
        } else {
            i = 0;
            while (size > i) {
                if (StarRec_DynArray_Get(inst->domains, i, &elem) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811d608);
                    i = size;
                } else {
                    i++;
                    if (StarRec_PAL_strcmp(elem->name, domain) == 0) {
                        i = size;
                        found = 1;
                    }
                }
            }
            if (found == 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811d650);
                elem = 0;
            }
        }
    }
    return elem;
}
