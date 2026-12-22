/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");
int StarRec_DecoderMgr_SetParam(void *mgr, void *decoder, const char *name, const char *value) __asm__("FUN_0809e9a0");

extern char s_08128744[], s_081287bc[], s_08128964[], s_0812b8c0[], s_0812bb68[], s_0812bca0[], s_0812bcd8[],
    s_0812bd08[], s_0812bd48[], s_0812bd7c[], s_0812bdc0[], s_0812be04[], s_0812be44[], s_0812be78[], s_0812bebc[],
    s_0812bf20[], s_0812bf80[], s_0812bf98[], s_0812c000[];

extern cha;

static inline int prompterSendTTSSetParamDomainResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812bebc);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812bf20);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812bf80, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812bf98);
        ret = 9;
    }
    return ret;
}

int prompterTTSSetParamDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805d2c8");

int prompterTTSSetParamDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *domain = 0;
    const char *param = 0;
    const char *value = 0;
    int ret = 0;
    const char *status = s_08128744;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812bca0);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812bcd8);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812bcd8);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812bd08);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812bd48);
            } else if (GCFStruct_GetString(gcf, s_0812b8c0, &param) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812bd7c);
            } else if (GCFStruct_GetString(gcf, s_0812bb68, &value) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812bdc0);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812be04);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812be44);
            } else if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, param, value) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812be78);
            } else {
                status = s_08128964;
            }
            if (prompterSendTTSSetParamDomainResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812c000);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
