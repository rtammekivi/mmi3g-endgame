/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int CDispatcher_AddRespMsgListenerSrc(void *d, const char *svc, const char *src,
                                      int (*cb)(void *arg, struct GCFStruct *gcf), void *arg);
int prompterSetResetAMXModeRespMsgCb(void *arg, struct GCFStruct *gcf) __asm__("FUN_08054140");

int prompterRegisterPrompterInstance(struct PromptComp *comp, struct PromptInst *inst,
                                     const char *name) __asm__("FUN_08055ef8");

extern char s_0812098c[], s_081209e8[], s_08120a4c[], s_08120a94[], s_08120ae0[], s_08120b1c[], s_08120b5c[],
    s_08120bac[], s_08120bec[], s_08120bf4[], s_08120c34[], s_08120c80[], s_08120cc0[], s_08120d10[], s_08120d5c[];

int prompterRegisterPrompterInstance(struct PromptComp *comp, struct PromptInst *inst, const char *name)
{
    int ret = 1;
    struct GCFStruct *gcf = 0;
    void *fv = 0;
    unsigned int len = 0;

    if (comp == 0 || comp->cdispatcher == 0) {
        ret = 6;
    } else if (comp->params == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_0812098c);
        ret = 6;
    } else if (comp->params->svcName == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_081209e8);
        ret = 6;
    } else if (inst == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08120a4c);
        ret = 6;
    } else if (name == 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08120a94);
        ret = 6;
    } else if (GCFStruct_Init(&gcf) != 0) {
        CDispatcher_SendError2Router(comp->cdispatcher, s_08120ae0);
        ret = 9;
    } else {
        gcf->name = 0;
        gcf->type = 5;
        gcf->f4 = 5;
        len = StarRec_PAL_strlen(comp->params->svcName);
        if (len == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08120b1c);
            ret = 9;
        } else {
            gcf->name = internStarRec_PAL_calloc(len + 1, 1);
            if (gcf->name == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120b5c);
                ret = 9;
            } else if (StarRec_PAL_strcpy(gcf->name, comp->params->svcName) == 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120bac);
                ret = 9;
            } else if (GCFStruct_InitFV(&fv, s_08120bec) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120bf4);
                ret = 9;
            } else if (GCFStruct_setFVValueIdentifier(fv, name) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120c34);
                ret = 9;
            } else if (GCFStruct_AppendFV(gcf, fv) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120c80);
                ret = 9;
            } else if (CDispatcher_SendGCFStruct2Router(comp->cdispatcher, gcf) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120cc0);
                ret = 9;
            } else {
                gcf = 0;
                if (CDispatcher_AddRespMsgListenerSrc(comp->cdispatcher, comp->params->svcName, name,
                                                      prompterSetResetAMXModeRespMsgCb, inst) != 0) {
                    CDispatcher_SendError2Router(comp->cdispatcher, s_08120d10);
                    ret = 9;
                }
            }
        }
        if (gcf != 0) {
            if (GCFStruct_FreeGCFStruct(gcf) != 0) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_08120d5c);
                ret = 9;
            }
        }
    }
    return ret;
}
