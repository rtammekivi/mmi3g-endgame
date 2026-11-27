/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char key_error[] __asm__("s_08382d0c");
extern const char BSS_DUN_ERROR_DEFAULT[] __asm__("s_08382db0");
extern const char BSS_DUN_OK[] __asm__("s_08383028");
extern const char key_data[] __asm__("s_08382d80");
extern const char str_empty[] __asm__("d_08382d88");
extern const char READ_ERROR_DEFAULT[] __asm__("s_08382d8c");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_08382d14");
extern const char BSS_DUN_DISCONNECTED[] __asm__("s_08383034");
extern const char msg_creating_event[] __asm__("s_0838304c");
extern const char key_handle[] __asm__("s_0838305c");
extern const char key_reason[] __asm__("s_08383064");
extern const char BSS_DISCONNECT_REASON_OTHER[] __asm__("s_0838306c");
extern const char msg_appending_event[] __asm__("s_08383088");
extern const char msg_send_failed[] __asm__("s_083830a4");

void dun_Disconnect(struct dun *self)
{
    int sent;

    if (self == 0)
        return;
    sent = dun_Reply(self, 0, key_error, BSS_DUN_ERROR_DEFAULT);
    sent += dun_Reply(self, 1, key_error, BSS_DUN_OK);
    sent += dun_Reply(self, 2, key_error, BSS_DUN_ERROR_DEFAULT);
    sent += dun_Reply(self, 3, key_error, BSS_DUN_OK);
    dun_AppendData(self, 5, key_data, str_empty);
    dun_Reply(self, 5, key_error, READ_ERROR_DEFAULT);
    dun_Reply(self, 6, key_error, WRITE_ERROR_DEFAULT);
    if (sent == 0) {
        void *event = 0;
        struct dun *d = self;

        if (self->name != 0) {
            if (GCFStruct_CreateEvnt(self->name, BSS_DUN_DISCONNECTED, &event) != 0) {
                dun_SendError(*self->owner, msg_creating_event);
            } else {
                if (GCFStruct_AppendIntFV(event, key_handle, self->id) != 0
                    || GCFStruct_AppendIdentFV(event, key_reason, BSS_DISCONNECT_REASON_OTHER) != 0)
                    dun_SendError(*self->owner, msg_appending_event);
                if (CDispatcher_SendGCFStruct2Router(*d->owner, event) != 0) {
                    dun_SendError(*d->owner, msg_send_failed);
                    GCFStruct_FreeGCFStruct(event);
                }
            }
        }
    }
    self->state = 0;
    if (self->io != 0) {
        _io_close(self->io);
        self->io = 0;
    }
    self->ch.answer = 0;
    self->rcodec = 0;
    self->wcodec = 0;
    internStarRec_PAL_free(self->name);
    self->name = 0;
}
