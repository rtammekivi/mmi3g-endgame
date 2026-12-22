/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int GCFStruct_CreateRespHeader(struct GCFStruct *gcf, struct GCFStruct **resp);
int GCFStruct_InitListFV(void **list, const char *name);
int GCFStruct_AppendStringListFV(void *list, const char *value);
int GCFStruct_AppendListFV(void *list, void *fv);
int GCFStruct_FreeFV(void *fv);

extern char s_08130380[], s_08130424[], s_08130de0[], s_08131118[], s_08131148[], s_08131170[], s_081311a0[],
    s_081311f4[], s_08131260[], s_0813126c[], s_08131300[], s_08131308[], s_0813139c[], s_08131418[], s_08131488[],
    s_081314f8[], s_08131570[], s_081315ec[], s_0813165c[], s_08131670[], s_081316dc[], s_0813172c[];

static inline int prompterSendGetVersionResp(void *cdispatcher, struct GCFStruct *gcf)
{
    int ret = 1;
    void *defList = 0;
    void *defStrings = 0;
    void *needList = 0;
    void *needStrings = 0;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_081311a0);
        ret = 6;
    } else {
        if (GCFStruct_InitListFV(&defList, s_08130424) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081311f4);
            ret = 9;
        } else if (GCFStruct_InitListFV(&defStrings, 0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081314f8);
            ret = 9;
        } else if (GCFStruct_AppendStringListFV(defStrings, s_08131260) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_0813126c);
            ret = 9;
        } else if (GCFStruct_AppendStringListFV(defStrings, s_08131300) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08131308);
            ret = 9;
        } else if (GCFStruct_AppendListFV(defList, defStrings) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_0813139c);
            ret = 9;
        } else if (GCFStruct_AppendFV(gcf, defList) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08131418);
            ret = 9;
        } else if (GCFStruct_InitListFV(&needList, s_08130de0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08131488);
            ret = 9;
        } else if (GCFStruct_InitListFV(&needStrings, 0) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081314f8);
            ret = 9;
        } else if (GCFStruct_AppendListFV(needList, needStrings) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08131570);
            ret = 9;
        } else if (GCFStruct_AppendFV(gcf, needList) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081315ec);
            ret = 9;
        } else if (GCFStruct_AppendIdentFV(gcf, s_0813165c, s_08130380) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_08131670);
            ret = 9;
        } else if (CDispatcher_SendGCFStruct2Router(cdispatcher, gcf) != 0) {
            CDispatcher_SendError2Router(cdispatcher, s_081316dc);
            ret = 9;
        } else {
            gcf = 0;
        }
        if (ret != 1) {
            if (defStrings != 0) {
                GCFStruct_FreeFV(defStrings);
                defStrings = 0;
            }
            if (defList != 0) {
                GCFStruct_FreeFV(defList);
                defList = 0;
            }
            if (needStrings != 0) {
                GCFStruct_FreeFV(needStrings);
                needStrings = 0;
            }
            if (needList != 0) {
                GCFStruct_FreeFV(needList);
                needList = 0;
            }
        }
    }
    if (gcf != 0)
        GCFStruct_FreeGCFStruct(gcf);
    return ret;
}

int prompt_GetVersion(void *arg, struct GCFStruct *gcf) __asm__("FUN_08060b8c");

int prompt_GetVersion(void *arg, struct GCFStruct *gcf)
{
    struct PromptComp *comp = 0;
    struct GCFStruct *resp = 0;
    int ret = 0;

    if (arg == 0) {
        ret = 1;
    } else {
        comp = arg;
        if (comp->cdispatcher == 0) {
            ret = 1;
        } else if (gcf == 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08131118);
            ret = 1;
        } else if (gcf->type != 1) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08131148);
            ret = 1;
        } else if (GCFStruct_CreateRespHeader(gcf, &resp) != 0) {
            CDispatcher_SendError2Router(comp->cdispatcher, s_08131170);
            ret = 1;
        } else {
            if (prompterSendGetVersionResp(comp->cdispatcher, resp) != 1) {
                CDispatcher_SendError2Router(comp->cdispatcher, s_0813172c);
                GCFStruct_FreeGCFStruct(resp);
                resp = 0;
                ret = 1;
            } else {
                resp = 0;
            }
        }
    }
    return ret;
}
