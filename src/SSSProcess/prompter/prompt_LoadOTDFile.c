/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");
int prompterLoadOTD(struct PromptInst *inst, const unsigned char *fileName,
                    const char *filePath) __asm__("FUN_08057904");

extern char s_08128744[], s_08128964[], s_08129a10[], s_0812cea4[], s_0812ced4[], s_0812cf00[], s_0812cf34[],
    s_0812cf70[], s_0812cf98[], s_0812cfcc[], s_0812d004[], s_0812d010[], s_0812d044[], s_0812d098[], s_0812d0d0[],
    s_0812d100[], s_0812d118[], s_0812d148[], s_0812d17c[], s_0812d1ac[], s_0812d1dc[], s_0812d20c[], s_0812d240[],
    s_0812d288[], s_0812d2e0[], s_0812d334[], s_0812d344[], s_0812d3a0[];

extern char s_0811e534[];

static inline const char *prompterLoadOTDFile(struct PromptInst *inst, const unsigned char *file)
{
    const char *status = s_08128964;
    char *dir;
    unsigned int len;
    int done = 0;

    if (inst == 0 || inst->cdispatcher == 0) {
        status = s_08128744;
    } else if (inst->f160 == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0812d044);
        status = s_08128744;
    } else if (file == 0) {
        CDispatcher_SendError2Router(inst->cdispatcher, s_0812d098);
        status = s_08128744;
    } else {
        len = StarRec_PAL_strlen((const char *)file);
        if (len > 4) {
            if (prompterLoadOTD(inst, file, inst->f160->str) != 1) {
                CDispatcher_SendError2Router(inst->cdispatcher, s_0812d0d0);
                status = s_0812d100;
            } else {
                len--;
                while (done != 1 && file[len] != '/' && file[len] != 92) {
                    if (len != 0)
                        len--;
                    else
                        done = 1;
                }
                if (len > 1) {
                    dir = internStarRec_PAL_calloc(len + 2, 1);
                    if (dir == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812d118);
                        status = s_08128744;
                    } else if (StarRec_PAL_strncpy(dir, (const char *)file, len + 1) == 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812d148);
                        status = s_08128744;
                    } else if (inst->subdir == 0) {
                        if (dynstring_init(&inst->subdir) != 0) {
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0812d17c);
                            status = s_08128744;
                        } else if (dynstring_append(inst->subdir, dir) != 0) {
                            dynstring_deInit(&inst->subdir);
                            CDispatcher_SendError2Router(inst->cdispatcher, s_0812d1dc);
                            status = s_08128744;
                        }
                    } else if (dynstring_reset(inst->subdir) != 0) {
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812d1ac);
                        status = s_08128744;
                    } else if (dynstring_append(inst->subdir, dir) != 0) {
                        dynstring_deInit(&inst->subdir);
                        CDispatcher_SendError2Router(inst->cdispatcher, s_0812d1dc);
                        status = s_08128744;
                    }
                    if (dir != 0)
                        internStarRec_PAL_free(dir);
                } else if (inst->subdir != 0) {
                    dynstring_deInit(&inst->subdir);
                }
            }
        } else {
            CDispatcher_SendError2Router(inst->cdispatcher, s_0812d20c);
            status = s_08128744;
        }
    }
    return status;
}

static inline int prompterSendLoadOTDFileResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d288);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d2e0);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812d334, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d344);
        ret = 9;
    }
    return ret;
}

int prompt_LoadOTDFile(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805dea0");

int prompt_LoadOTDFile(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *file = 0;
    const char *name = 0;
    int mismatch = 0;
    int ret = 0;
    const char *status = s_08128744;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812cea4);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812ced4);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812cf00);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cf34);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812cf70);
            } else {
                if (StarRec_PAL_MutexWait(inst->runningMutex) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812cf98);
                }
                if (inst->runningDomain == 0)
                    mismatch = 1;
                else if (StarRec_PAL_strcmp(inst->runningDomain, s_0811e534) != 0)
                    mismatch = 1;
                if (inst->running == 1 && mismatch == 0) {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812cfcc);
                    }
                    status = s_08129a10;
                } else {
                    if (StarRec_PAL_MutexSignal(inst->runningMutex) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812cfcc);
                    }
                    if (GCFStruct_GetString(gcf, s_0812d004, &file) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812d010);
                    } else {
                        status = prompterLoadOTDFile(inst, (const unsigned char *)file);
                        if (status == 0) {
                            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d240);
                            status = s_08128744;
                        }
                    }
                }
            }
            if (prompterSendLoadOTDFileResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d3a0);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
            resp = 0;
        }
    }
    return ret;
}
