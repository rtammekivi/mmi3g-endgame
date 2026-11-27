/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "dun.h"

extern const char msg_not_connected[] __asm__("s_083831b0");
extern const char msg_readable[] __asm__("s_083831c8");
extern const char msg_connected[] __asm__("s_083831ec");
extern const char key_error[] __asm__("s_08382d0c");
extern const char CONNECT_ERROR_NONE[] __asm__("s_08383028");
extern const char msg_reply_failed[] __asm__("s_08383218");
extern const char msg_closed[] __asm__("s_08383230");

int dun_io_callback(int *event, struct dun *self)
{
    void **owner = self->owner;

    if (self->state == 0) {
        dun_SendError(*owner, msg_not_connected);
        return 1;
    }
    switch (*event) {
    case 5:
        CDispatcher_SendInfo2Router(*owner, msg_readable);
        if (self->slots[5] != 0)
            dun_ReadEvent(self);
        break;
    case 3:
        if (self->slots[6] != 0)
            dun_WriteEvent(self);
        break;
    case 0:
        CDispatcher_SendInfo2Router(*owner, msg_connected);
        if (dun_Reply(self, 0, key_error, CONNECT_ERROR_NONE) == 0
            && dun_Reply(self, 2, key_error, CONNECT_ERROR_NONE) == 0)
            dun_SendError(*self->owner, msg_reply_failed);
        self->codec = (void *)1;
        break;
    case 1:
    case 2:
        CDispatcher_SendInfo2Router(*owner, msg_closed);
        dun_Disconnect(self);
        break;
    }
    return 1;
}
