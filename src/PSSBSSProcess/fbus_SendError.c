/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "bssfbus.h"

void fbus_SendError(struct bssfbus *self, const char *msg)
{
    CDispatcher_SendError2Router(self->owner, msg);
}
