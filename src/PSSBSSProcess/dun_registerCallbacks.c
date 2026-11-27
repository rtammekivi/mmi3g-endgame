/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_register_failed[] __asm__("s_08382e4c");

int dun_registerCallbacks(struct dun_module *self, struct dun_callback *cb)
{
    int fail = 0;

    if (self == 0)
        return 1;
    while (cb->msg != 0 && !fail) {
        if (CDispatcher_AddCallMsgListener(self->owner, *self->dispatcher, cb->msg, cb->a, cb->b, cb->c, self) != 0) {
            fail = 1;
            CDispatcher_SendError2Router(self->owner, msg_register_failed);
        }
        cb++;
    }
    return fail;
}
