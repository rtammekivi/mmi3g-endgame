/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "spm.h"

extern char s_081443b8[];
int SCLList_Contains(void *lists, const char *name) __asm__("FUN_08084210");
int SPMCheckSCL(void *cdispatcher, const char *name, char **path) __asm__("FUN_08078bb4");
void SPMCheck_FreePath(void *cdispatcher, char **path) __asm__("FUN_08078e28");
int SPM_ConvertListAvailableCB(void *data, struct GCFStruct *msg) __asm__("FUN_08073964");

extern char s_081448a0[], s_0814633c[], s_08146374[], s_081463bc[], s_081463e4[];

int SPM_ConvertListAvailableCB(void *data, struct GCFStruct *msg)
{
    struct SPM *spm = data;
    const char *name = 0;
    char *path = 0;
    int ret = 0;
    int status = 1;

    if (spm == 0 || msg == 0)
        return 1;
    if (msg->type != 1) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_0814633c);
        status = 6;
        ret = 1;
    } else if (GCFStruct_GetString(msg, s_081448a0, &name) != 0) {
        CDispatcher_SendError2Router(spm->cdispatcher, s_08146374);
        status = 6;
        ret = 1;
    } else if (StarRec_PAL_strcmp(s_081443b8, name) == 0) {
        status = 6;
        CDispatcher_SendError2Router(spm->cdispatcher, s_081463bc);
    } else if (SCLList_Contains(spm->lists, name) != 1 && SPMCheckSCL(spm->cdispatcher, name, &path) != 1) {
        if (path == 0)
            status = 6;
        else
            status = 4;
    }
    if (path != 0)
        SPMCheck_FreePath(spm->cdispatcher, &path);
    if (BuildAndSendSimpleResp(spm->cdispatcher, status, msg) != 1) {
        ret = 1;
        CDispatcher_SendError2Router(spm->cdispatcher, s_081463e4);
    }
    return ret;
}
