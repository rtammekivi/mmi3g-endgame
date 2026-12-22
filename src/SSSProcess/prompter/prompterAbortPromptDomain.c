/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterAbort(struct PromptInst *inst) __asm__("FUN_0805614c");
int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                struct PromptDomain **elem) __asm__("FUN_080545d0");

int prompterAbortPromptDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805626c");

extern char s_0811e534[], s_08120fd4[], s_0812100c[], s_0812103c[], s_0812107c[], s_081210ac[], s_081210e8[],
    s_0812112c[], s_08121168[];

int prompterAbortPromptDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct PromptDomain *domain = 0;
    int ret = 0;
    int abort = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08120fd4);
            ret = 1;
        } else if (gcf->type != 3) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812100c);
            ret = 1;
        } else if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &domain) != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812103c);
            ret = 1;
        } else if (inst == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812107c);
            ret = 1;
        } else {
            if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_081210ac);
            }
            if (inst->running == 1 && inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                if (inst->domainPromptRunning == 1) {
                    abort = 1;
                } else {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081210e8);
                }
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812112c);
                }
                if (abort == 1) {
                    if (prompterAbort(inst) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_08121168);
                        ret = 1;
                    }
                }
            } else {
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812112c);
                }
            }
        }
    }
    return ret;
}
