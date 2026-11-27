/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sap.h"

void sap_trace(int level, struct sap_module *m, const char *msg)
{
    switch (level) {
    case 1:
    case 2:
        if (m != 0)
            CDispatcher_SendInfo2Router(m->owner, msg);
        break;
    case 3:
    case 4:
        if (m != 0)
            CDispatcher_SendError2Router(m->owner, msg);
        break;
    }
}
