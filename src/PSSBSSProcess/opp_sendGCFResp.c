/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

extern const char msg_invalid_parameter[] __asm__("s_08379304");
extern const char msg_append_ident[] __asm__("s_0837932c");
extern const char msg_send_failed[] __asm__("s_08379364");

int opp_sendGCFResp(void **owner, void *resp, const char *ident, const char *value)
{
    int ret = 0;

    if (owner == 0) {
        ret = 1;
    } else if (resp == 0 || ident == 0 || value == 0) {
        CDispatcher_SendError2Router(*owner, msg_invalid_parameter);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(resp, ident, value) != 0) {
        CDispatcher_SendError2Router(*owner, msg_append_ident);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(*owner, resp) != 0) {
        CDispatcher_SendError2Router(*owner, msg_send_failed);
        ret = 1;
    }
    return ret;
}
