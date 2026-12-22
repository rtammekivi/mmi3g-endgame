/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetAMXMode4DomainName(struct PromptInst *inst, const char *domain, char **mode) __asm__("FUN_08054970");

int prompterSetResetAMXMode(struct PromptInst *inst, int option) __asm__("FUN_08054a6c");

extern char s_0811ca74[], s_0811d8a0[], s_0811d8f4[], s_0811d948[], s_0811d9a0[], s_0811d9d4[], s_0811da10[],
    s_0811da50[], s_0811da90[], s_0811dac4[], s_0811dad0[], s_0811db10[], s_0811db1c[], s_0811db2c[], s_0811db68[],
    s_0811db7c[], s_0811dbbc[], s_0811dbf4[], s_0811dc30[];

int prompterSetResetAMXMode(struct PromptInst *inst, int option)
{
    int ret = 1;
    char *mode = 0;
    struct GCFStruct *gcf = 0;

    if (inst != 0 && inst->cdispatcher != 0) {
        if (inst->name == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d8a0);
        } else if (inst->amxModeMutex == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d8f4);
        } else if (inst->runningDomain == 0) {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0811d948);
        } else {
            if (GCFStruct_Init(&gcf) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811d9a0);
                ret = 9;
            } else if (GCFStruct_AddGCFAddr(&gcf->src, inst->name) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811d9d4);
                ret = 9;
            } else if (GCFStruct_AddGCFAddr(&gcf->dst, s_0811ca74) != 0) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0811da10);
                ret = 9;
            } else {
                inst->msgCount++;
                gcf->type = 1;
                gcf->id = inst->msgCount;
                if (prompterGetAMXMode4DomainName(inst, inst->runningDomain, &mode) != 1) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811da50);
                } else if (mode == 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811da90);
                } else if (GCFStruct_AppendStringFV(gcf, s_0811dac4, mode) != 0) {
                    CDispatcher_SendError2Router(inst->cdispatcher, s_0811dad0);
                    ret = 9;
                } else {
                    if (option == 1) {
                        if (GCFStruct_AppendIdentFV(gcf, s_0811db10, s_0811db1c) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811db2c);
                            ret = 9;
                        }
                    } else if (GCFStruct_AppendIdentFV(gcf, s_0811db10, s_0811db68) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0811db7c);
                        ret = 9;
                    }
                    if (ret == 1) {
                        if (StarRec_PAL_MutexWait(inst->amxModeMutex) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811dbbc);
                        }
                        if (option == 1)
                            inst->setPending = 1;
                        else
                            inst->resetPending = 1;
                        if (StarRec_PAL_MutexSignal(inst->amxModeMutex) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811dbf4);
                        }
                        if (CDispatcher_SendGCFStruct2Router(inst->cdispatcher, gcf) != 0) {
                            ret = 9;
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0811dc30);
                            if (StarRec_PAL_MutexWait(inst->amxModeMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_0811dbbc);
                            }
                            if (option == 1)
                                inst->setPending = 0;
                            else
                                inst->resetPending = 0;
                            if (StarRec_PAL_MutexSignal(inst->amxModeMutex) != 0) {
                                CDispatcher_SendError2Router(inst->cdispatcher, s_0811dbf4);
                            }
                        } else
                            gcf = 0;
                    }
                }
            }
            if (gcf != 0)
                GCFStruct_FreeGCFStruct(gcf);
        }
    }
    return ret;
}
