/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_invalid_parameter[] __asm__("s_0837d4fc");
extern const char key_result[] __asm__("s_0837d3b0");
extern const char msg_append_ident[] __asm__("s_0837d524");
extern const char key_reason[] __asm__("s_0837d55c");
extern const char msg_append_string[] __asm__("s_0837d564");
extern const char msg_send_failed[] __asm__("s_0837d59c");

int a2dp_SendErrorResponse(struct a2dp *self, void *resp, const char *error, const char *reason)
{
    int ret = 0;

    if (self == 0) {
        ret = 1;
    } else if (resp == 0 || error == 0 || reason == 0) {
        CDispatcher_SendError2Router(self->owner, msg_invalid_parameter);
        ret = 1;
    } else if (GCFStruct_AppendIdentFV(resp, key_result, error) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_append_ident);
        ret = 1;
    } else if (GCFStruct_AppendStringFV(resp, key_reason, reason) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_append_string);
        ret = 1;
    } else if (CDispatcher_SendGCFStruct2Router(self->owner, resp) != 0) {
        CDispatcher_SendError2Router(self->owner, msg_send_failed);
        ret = 1;
    }
    return ret;
}
