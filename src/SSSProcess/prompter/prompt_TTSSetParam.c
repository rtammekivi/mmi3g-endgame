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

extern char s_08128744[], s_08128964[], s_0812b8c0[], s_0812bb68[], s_0812d788[], s_0812d7b8[], s_0812d7e4[],
    s_0812d818[], s_0812d854[], s_0812d87c[], s_0812d8ac[], s_0812d8dc[], s_0812d918[], s_0812d970[], s_0812d9c4[],
    s_0812d9d8[], s_0812da34[];

extern char s_0811e534[];

static inline int prompterSendTTSSetParamResp(void *cdispatcher, struct GCFStruct *gcf, const char *status)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d918);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d970);
        ret = 6;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0812d9c4, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812d9d8);
        ret = 9;
    }
    return ret;
}

int prompt_TTSSetParam(void *arg, struct GCFStruct *gcf) __asm__("FUN_0805e488");

int prompt_TTSSetParam(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp;
    int ret = 0;
    struct PromptInst *inst = 0;
    struct GCFStruct *resp = 0;
    const char *name = 0;
    const char *param = 0;
    const char *value = 0;
    const char *status;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d788);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d7b8);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_0812d7e4);
            ret = 1;
        } else {
            if (prompterGetPrompterInstance(comp, s_0811e534, &inst, &name) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d818);
                status = s_08128744;
            } else if (inst == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d854);
                status = s_08128744;
            } else if (GCFStruct_GetString(gcf, s_0812b8c0, &param) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d87c);
                status = s_08128744;
            } else if (GCFStruct_GetString(gcf, s_0812bb68, &value) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d8ac);
                status = s_08128744;
            } else if (StarRec_DecoderMgr_SetParam(inst->f100, inst->ttsDecoder, param, value) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812d8dc);
                status = s_08128744;
            } else {
                status = s_08128964;
            }
            if (prompterSendTTSSetParamResp(comp->cdispatcher, resp, status) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0812da34);
                GCFStruct_FreeGCFStruct(resp);
                ret = 1;
            }
        }
    }
    return ret;
}
