/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");

extern char s_08128478[], s_081284c4[], s_08128510[], s_0812855c[], s_081285a8[];

int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name, const char *value)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08128478);
        ret = 6;
    } else if (name == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_081284c4);
        ret = 6;
    } else if (value == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_08128510);
        ret = 6;
    } else if (GCFStruct_AppendIdentFV(gcf, name, value) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812855c);
        ret = 9;
    } else if (CDispatcher_SendGCFStruct2Router(cdispatcher, gcf) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_081285a8);
        ret = 9;
    }
    return ret;
}
