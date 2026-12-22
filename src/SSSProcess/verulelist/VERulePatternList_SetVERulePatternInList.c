/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "verulelist.h"

struct GCFStruct {
    int type;
};

int CDispatcher_SendGCFStruct2Router(void *cdispatcher, struct GCFStruct *gcf);
int GCFStruct_CreateRespHeader(struct GCFStruct *req, struct GCFStruct **resp);
int GCFStruct_GetString(struct GCFStruct *gcf, const char *name, const char **value);
int GCFStruct_AppendIdentFV(struct GCFStruct *gcf, const char *name, const char *value);
int GCFStruct_FreeGCFStruct(struct GCFStruct *gcf);
int VERulePatternList_SetVERulePatternInList(struct VERulePatternList *handle, struct GCFStruct *msg)
    __asm__("FUN_08070ce8");

extern char s_08143610[], s_08143654[], s_08143698[], s_081436e0[], s_081436e8[], s_08143738[], s_08143744[],
    s_08143798[], s_081437a0[], s_081437c0[], s_081437e0[], s_0814382c[];

int VERulePatternList_SetVERulePatternInList(struct VERulePatternList *handle, struct GCFStruct *msg)
{
    struct VERulePatternList *list = 0;
    const char *rulename = 0;
    const char *patternfile = 0;
    struct GCFStruct *resp = 0;
    int ret;

    if (handle == 0)
        return 1;
    list = handle;
    if (msg == 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08143610);
        return 1;
    }
    if (msg->type != 1) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08143654);
        return 1;
    }
    if (GCFStruct_CreateRespHeader(msg, &resp) != 0) {
        CDispatcher_SendError2Router(list->cdispatcher, s_08143698);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_081436e0, &rulename) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(list->cdispatcher, s_081436e8);
        return 1;
    }
    if (GCFStruct_GetString(msg, s_08143738, &patternfile) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(list->cdispatcher, s_08143744);
        return 1;
    }
    if (SSVERulePatternList_FindVERuleInList(list, rulename, patternfile) != 0 &&
        SSVERulePatternList_SetVERulePatternInList(list, rulename, patternfile) != 0)
        ret = GCFStruct_AppendIdentFV(resp, s_08143798, s_081437a0);
    else
        ret = GCFStruct_AppendIdentFV(resp, s_08143798, s_081437c0);
    if (ret != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(list->cdispatcher, s_081437e0);
        return 1;
    }
    if (CDispatcher_SendGCFStruct2Router(list->cdispatcher, resp) != 0) {
        GCFStruct_FreeGCFStruct(resp);
        CDispatcher_SendError2Router(list->cdispatcher, s_0814382c);
        return 1;
    }
    return 0;
}
