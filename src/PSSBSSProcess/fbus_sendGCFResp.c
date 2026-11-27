/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

extern const char msg_invalid_parameter[] __asm__("s_0837bac0");
extern const char msg_append_ident[] __asm__("s_0837bae8");
extern const char msg_send_failed[] __asm__("s_0837bb20");

int fbus_sendGCFResp(struct bssfbus *self, void *resp, const char *ident, const char *value)
{
    int ret = 0;

    if (self == 0) {
        ret = 1;
    } else if (resp == 0 || ident == 0 || value == 0) {
        fbus_SendError(self, msg_invalid_parameter);
        ret = 1;
    } else {
        if (GCFStruct_AppendIdentFV(resp, ident, value) != 0) {
            fbus_SendError(self, msg_append_ident);
            ret = 1;
        }
        if (CDispatcher_SendGCFStruct2Router(self->owner, resp) != 0) {
            fbus_SendError(self, msg_send_failed);
            ret = 1;
        }
    }
    return ret;
}
