/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterGetPrompterInstance(struct PromptComp *comp, const char *domain, struct PromptInst **inst,
                                const char **name) __asm__("FUN_080545d0");
int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *key, const char **value);
int GCFStruct_GetInteger(struct GCFStruct *gcf, const char *key, int **value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");
int StarRec_DecoderMgr_GetParam(void *mgr, void *decoder, const char *name, void *value,
                                unsigned int *size) __asm__("FUN_0809ea00");

extern char s_08128744[], s_081287bc[], s_08128964[], s_0812b7e4[], s_0812b81c[], s_0812b84c[], s_0812b88c[],
    s_0812b8c0[], s_0812b8cc[], s_0812b910[], s_0812b950[], s_0812b984[], s_0812b9c4[], s_0812b9fc[], s_0812ba40[],
    s_0812baa4[], s_0812bb08[], s_0812bb68[], s_0812bb74[], s_0812bbe4[], s_0812bbfc[], s_0812bc64[], s_0811f08c[];

extern cha;

static inline int prompterSendTTSGetParamDomainResp(void *cdispatcher, struct GCFStruct *gcf, const char *value,
                                                    const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ba40);
        ret = 6;
    } else if (value == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812baa4);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812bb08);
        ret = 6;
    } else if (GCFStruct_AppendStringFV(gcf, s_0812bb68, value) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812bb74);
        ret = 9;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812bbe4, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812bbfc);
        ret = 9;
    }
    return ret;
}

int prompterTTSGetParamDomain(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805d078");

int prompterTTSGetParamDomain(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *status = s_08128744;
    const char *domain = 0;
    const char *param = 0;
    char *value = 0;
    const char *name = 0;
    unsigned int size = 0;
    int ret = 0;
    const char *result;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b7e4);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b81c);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812b81c);
            ret = 1;
        } else {
            if (GCFStruct_GetString(gcf, s_081287bc, &domain) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b84c);
            } else if (StarRec_PAL_strlen(domain) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b88c);
            } else if (GCFStruct_GetString(gcf, s_0812b8c0, &param) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b8cc);
            } else if (prompterGetPrompterInstance(comp, domain, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b910);
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812b950);
            } else {
                if (StarRec_DecoderMgr_GetParam(inst->f100, inst->ttsDecoder, param, value, &size) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812b9fc);
                } else if (size == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812b984);
                } else {
                    value = internStarRec_PAL_calloc(size, 1);
                    if (value == 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812b9c4);
                    } else if (StarRec_DecoderMgr_GetParam(inst->f100, inst->ttsDecoder, param, value, &size) != 0) {
                        CDispatcher_SendError2Router(comp->cdispatcher, s_0812b9fc);
                    } else {
                        status = s_08128964;
                    }
                }
            }
            if (StarRec_PAL_strcmp(s_08128964, status) != 0)
                result = s_0811f08c;
            else
                result = value;
            if (prompterSendTTSGetParamDomainResp(comp->cdispatcher, resp, result, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812bc64);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
            if (value != 0)
                internStarRec_PAL_free(value);
        }
    }
    return ret;
}
