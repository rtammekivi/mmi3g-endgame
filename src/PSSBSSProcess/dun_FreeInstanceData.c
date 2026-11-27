/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char key_error[] __asm__("s_08382d0c");
extern const char BSS_DUN_ERROR_DEFAULT[] __asm__("s_08382db0");
extern const char msg_append_ident[] __asm__("s_08382dc8");
extern const char msg_send_failed[] __asm__("s_08382e04");

void dun_FreeInstanceData(struct dun *self)
{
    unsigned i;

    for (i = 0; i < 7; i++) {
        if (self->slots[i] != 0) {
            if (GCFStruct_AppendIdentFV(self->slots[i], key_error, BSS_DUN_ERROR_DEFAULT) != 0)
                dun_SendError(*self->owner, msg_append_ident);
            if (CDispatcher_SendGCFStruct2Router(*self->owner, self->slots[i]) != 0) {
                dun_SendError(*self->owner, msg_send_failed);
                GCFStruct_FreeGCFStruct(self->slots[i]);
            }
            self->slots[i] = 0;
        }
    }
    if (self->io != 0) {
        _io_close(self->io);
        self->io = 0;
    }
    self->id = 0;
    self->owner = 0;
    self->state = 0;
    self->gateway = 0;
}
