/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterAbort(struct PromptInst *inst) __asm__("FUN_0805614c");
int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                struct PromptDomain **elem) __asm__("FUN_080545d0");

int prompterAbortPrompt(void *arg, struct GCFStruct *gcf) __asm__("FUN_080563ac");

extern char s_0811e534[], s_0812119c[], s_081211d0[], s_081211fc[], s_08121238[], s_08121264[], s_08121298[],
    s_081212d4[], s_0812130c[];

int prompterAbortPrompt(void *arg, struct GCFStruct *gcf)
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
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812119c);
            ret = 1;
        } else if (gcf->type != 3) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081211d0);
            ret = 1;
        } else if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &domain) != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_081211fc);
            ret = 1;
        } else if (inst == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08121238);
            ret = 1;
        } else {
            if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08121264);
            }
            if (inst->running == 1 && inst->aborted == 0 && inst->f252 == 0 && inst->shutdownRunning == 0) {
                if (inst->runningDomain != 0) {
                    if (StarRec_PAL_strcmp(inst->runningDomain, s_0811e534) == 0)
                        abort = 1;
                } else {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08121298);
                }
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081212d4);
                }
                if (abort == 1) {
                    if (prompterAbort(inst) != 1) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812130c);
                        ret = 1;
                    }
                }
            } else {
                if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_081212d4);
                }
            }
        }
    }
    return ret;
}
