/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "pss.h"

void a2dp_SendError(struct a2dp *self, const char *msg)
{
    CDispatcher_SendError2Router(self->owner, msg);
}
