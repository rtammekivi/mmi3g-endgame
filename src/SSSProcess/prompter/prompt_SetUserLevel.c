/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, unsigned int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");

extern char s_08128744[], s_08128964[], s_08129a10[], s_0812da70[], s_0812daa4[], s_0812dad0[], s_0812db04[],
    s_0812db2c[], s_0812db58[], s_0812db8c[], s_0812dbc4[], s_0812dbcc[], s_0812dbf8[], s_0812dc38[], s_0812dc60[],
    s_0812dca0[], s_0812dcf8[], s_0812dd50[], s_0812dd60[], s_0812ddbc[];

extern char s_0811e534[];

static inline int prompterSendSetUserLevelResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812dca0);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812dcf8);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812dd50, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812dd60);
        ret = 9;
    }
    return ret;
}

int prompt_SetUserLevel(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805e61c");

int prompt_SetUserLevel(void *arg, struct GCFStruct *gcf)
{
    int mismatch = 0;
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    const char *name = 0;
    struct GCFStruct *resp = 0;
    unsigned int *level = 0;
    int ret = 0;
    const char *status;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812da70);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812daa4);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812dad0);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812db04);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812db2c);
                status = s_08128744;
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812db58);
                }
                if (inst->runningDomain == 0)
                    mismatch = 1;
                else if (StarRec_PAL_strcmp(inst->runningDomain, s_0811e534) != 0)
                    mismatch = 1;
                if (inst->running == 1 && mismatch == 0) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812db8c);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812db8c);
                    }
                    if (GCFStruct_GetInteger(gcf, s_0812dbc4, &level) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812dbcc);
                        status = s_08128744;
                    } else {
                        if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812dbf8);
                        }
                        if (*level <= 15) {
                            inst->userlevel = *level;
                            status = s_08128964;
                        } else {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812dc38);
                            status = s_08128744;
                        }
                        if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812dc60);
                        }
                    }
                }
            }
            if (prompterSendSetUserLevelResp(comp->cdispatcher, resp, status) != 1) {
                GCFStruct_FreeGCFStruct(resp);
                resp = 0;
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812ddbc);
            }
        }
    }
    return ret;
}
