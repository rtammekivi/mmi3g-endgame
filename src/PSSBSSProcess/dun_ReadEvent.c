/* asmtree-cflags: -gcc=3.4 -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "dun.h"

extern const char msg_calloc_failed[] __asm__("s_08382d50");
extern const char msg_read_error[] __asm__("s_08382d74");
extern const char key_data[] __asm__("s_08382d80");
extern const char str_empty[] __asm__("d_08382d88");
extern const char key_error[] __asm__("s_08382d0c");
extern const char READ_ERROR_DEFAULT[] __asm__("s_08382d8c");
extern const char READ_ERROR_NONE[] __asm__("s_08382da0");

void dun_ReadEvent(struct dun *self)
{
    void **owner = self->owner;
    char *buf;
    char *data;
    int n;

    buf = internStarRec_PAL_calloc(500, 1);
    if (buf == 0) {
        dun_SendError(*owner, msg_calloc_failed);
    } else {
        n = _io_read(self->io, buf, 500);
        if (n < 0) {
            dun_SendError(*owner, msg_read_error);
            dun_AppendData(self, 5, key_data, str_empty);
            dun_Reply(self, 5, key_error, READ_ERROR_DEFAULT);
        } else if (n > 0) {
            data = dun_Encode(owner, dun_ports[self->ch.port].codec, buf, n);
            if (data == 0
                || dun_AppendData(self, 5, key_data, data) == 0
                || dun_Reply(self, 5, key_error, READ_ERROR_NONE) == 0) {
                dun_SendError(*owner, msg_read_error);
                if (data)
                    internStarRec_PAL_free(data);
            }
        }
    }
    if (buf) {
        internStarRec_PAL_free(buf);
        buf = 0;
    }
}
