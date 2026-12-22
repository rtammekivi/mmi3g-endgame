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

extern char s_08128744[], s_08128964[], s_0812b8c0[], s_0812bb68[], s_0812d3d4[], s_0812d404[], s_0812d430[],
    s_0812d464[], s_0812d4a0[], s_0812d4c8[], s_0812d4f8[], s_0812d538[], s_0812d568[], s_0812d594[], s_0812d5d0[],
    s_0812d628[], s_0812d67c[], s_0812d6dc[], s_0812d6f0[], s_0812d74c[], s_0811f08c[];

extern char s_0811e534[];

static inline int prompterSendTTSGetParamResp(struct GCFStruct *gcf, void *cdispatcher, const char *value,
                                              const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d5d0);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d628);
        ret = 6;
    } else if (GCFStruct_AppendStringFV(gcf, s_0812bb68, value) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d67c);
        ret = 9;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812d6dc, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d6f0);
        ret = 9;
    }
    return ret;
}

int prompt_TTSGetParam(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805e260");

int prompt_TTSGetParam(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp;
    int ret = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *param = 0;
    unsigned int size = 0;
    char *value = 0;
    const char *status;
    const char *result;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d3d4);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d404);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d430);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d464);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d4a0);
                status = s_08128744;
            } else if (GCFStruct_GetString(gcf, s_0812b8c0, &param) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d4c8);
                status = s_08128744;
            } else if (StarRec_DecoderMgr_GetParam(inst->f100, inst->ttsDecoder, param, 0, &size) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d4f8);
                status = s_08128744;
            } else if (size == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d538);
                status = s_08128744;
            } else {
                value = internStarRec_PAL_calloc(size, 1);
                if (value == 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812d568);
                    status = s_08128744;
                } else if (StarRec_DecoderMgr_GetParam(inst->f100, inst->ttsDecoder, param, value, &size) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_0812d594);
                    status = s_08128744;
                } else {
                    status = s_08128964;
                }
            }
            if (StarRec_PAL_strcmp(s_08128964, status) != 0)
                result = s_0811f08c;
            else
                result = value;
            if (prompterSendTTSGetParamResp(resp, comp->cdispatcher, result, status) != 1) {
                ret = 1;
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d74c);
                GCFStruct_FreeGCFStruct(resp);
                resp = 0;
            }
            if (value != 0)
                internStarRec_PAL_free(value);
        }
    }
    return ret;
}
