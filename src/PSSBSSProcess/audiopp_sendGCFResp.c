/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "audiopp.h"

extern const char msg_invalid_component[] __asm__("s_08385308");
extern const char msg_invalid_parameter[] __asm__("s_0838533c");
extern const char msg_append_ident[] __asm__("s_08385368");
extern const char msg_send_failed[] __asm__("s_083853a4");

int audiopp_sendGCFResp(struct audiopp_module *m, void *resp, const char *ident, const char *value)
{
    int ret = 0;

    if (m == 0) {
        CDispatcher_SendError2Router(m->owner, msg_invalid_component);
        ret = 1;
    } else if (resp == 0 || ident == 0 || value == 0) {
        CDispatcher_SendError2Router(m->owner, msg_invalid_parameter);
        ret = 1;
    } else {
        if (GCFStruct_AppendIdentFV(resp, ident, value) != 0) {
            ret = 1;
            CDispatcher_SendError2Router(m->owner, msg_append_ident);
        }
        if (CDispatcher_SendGCFStruct2Router(m->owner, resp) != 0) {
            CDispatcher_SendError2Router(m->owner, msg_send_failed);
            ret = 1;
        }
    }
    if (ret != 0) {
        if (resp != 0)
            GCFStruct_FreeGCFStruct(resp);
    }
    return ret;
}
