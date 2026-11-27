/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

extern const char msg_reply_failed[] __asm__("s_08382ca0");

int dun_Reply(struct dun *self, int slot, const char *ident, const char *value)
{
    if (self->slots[slot] == 0)
        return 0;
    if (dun_sendGCFResp(self->owner, self->slots[slot], ident, value) != 0) {
        dun_SendError(*self->owner, msg_reply_failed);
        GCFStruct_FreeGCFStruct(self->slots[slot]);
    }
    self->slots[slot] = 0;
    if (slot == 5)
        self->rcodec = 0;
    if (slot == 6) {
        self->wcodec = 0;
        self->ch.answer = 0;
    }
    return 1;
}
