/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

extern const char msg_invalid_parameter[] __asm__("s_08380418");
extern const char key_result[] __asm__("s_0838020c");
extern const char msg_append_ident[] __asm__("s_08380440");
extern const char key_reason[] __asm__("s_08380478");
extern const char msg_append_string[] __asm__("s_08380480");
extern const char msg_send_failed[] __asm__("s_083804b8");

int avrcp_SendErrorResponse(struct avrcp *self, void *resp, const char *error, const char *reason)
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
