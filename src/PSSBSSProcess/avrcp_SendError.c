/* asmtree-cflags: -Os -fdelayed-branch -fno-reorder-blocks -fno-strict-aliasing -fno-gcse */
#include "pss.h"

void avrcp_SendError(struct avrcp *self, const char *msg)
{
    if (self && self->owner)
        CDispatcher_SendError2Router(self->owner, msg);
}
