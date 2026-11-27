/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

extern const char msg_write_failed[] __asm__("s_08382cfc");
extern const char key_error[] __asm__("s_08382d0c");
extern const char WRITE_ERROR_DEFAULT[] __asm__("s_08382d14");
extern const char msg_async_write[] __asm__("s_08382d28");
extern const char WRITE_ERROR_NONE[] __asm__("s_08382d3c");

void dun_WriteEvent(struct dun *self)
{
    struct dun_channel *ch = &self->ch;
    void **owner;
    struct dun_msg msg;
    int zero = 0;
    char *data;
    int n;

    data = ch->wptr;
    owner = self->owner;
    msg.type = zero;
    msg.data = data;
    n = _io_write(self->io, &msg, ch->wlen);
    if (n < 0) {
        dun_SendError(*owner, msg_write_failed);
        if (dun_Reply(self, 6, key_error, WRITE_ERROR_DEFAULT) == 0)
            dun_SendError(*owner, msg_async_write);
    } else {
        ch->wlen -= n;
        ch->wptr += n;
        if (ch->wlen > 0)
            return;
        if (dun_Reply(self, 6, key_error, WRITE_ERROR_NONE) == 0)
            dun_SendError(*owner, msg_async_write);
    }
    if (ch->wbuf) {
        internStarRec_PAL_free(ch->wbuf);
        ch->wbuf = (char *)zero;
    }
    ch->wlen = zero;
}
