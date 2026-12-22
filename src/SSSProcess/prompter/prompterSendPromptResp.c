/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "prompter.h"

int GCFStruct_AppendIntFV(struct GCFStruct *gcf, const char *key, int value);
int prompterSetErrorAndSendResp(void *cdispatcher, struct GCFStruct *gcf, const char *name,
                                const char *value) __asm__("FUN_0805b004");

int prompterSendPromptResp(struct GCFStruct *gcf, void *cdispatcher, const char *status, int selected,
                           const char *text) __asm__("FUN_0805e858");

extern char s_0811cacc[], s_0812ddf4[], s_0812de3c[], s_0812de80[], s_0812decc[], s_0812ded8[], s_0812df2c[],
    s_0812df3c[], s_0812df94[];

extern cha;

int prompterSendPromptResp(struct GCFStruct *gcf, void *cdispatcher, const char *status, int selected, const char *text)
{
    int ret = 1;

    if (cdispatcher == 0) {
        ret = 6;
    } else if (gcf == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ddf4);
        ret = 6;
    } else if (status == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812de3c);
        ret = 6;
    } else if (text == 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812de80);
        ret = 6;
    } else if (GCFStruct_AppendIntFV(gcf, s_0812decc, selected) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812ded8);
        ret = 9;
    } else if (GCFStruct_AppendStringFV(gcf, s_0812df2c, text) != 0) {
        CDispatcher_SendError2Router(cdispatcher, s_0812df3c);
        ret = 9;
    } else if (prompterSetErrorAndSendResp(cdispatcher, gcf, s_0811cacc, status) != 1) {
        CDispatcher_SendError2Router(cdispatcher, s_0812df94);
        ret = 9;
    }
    return ret;
}
