#include "scp.h"

typedef struct ISCoreDummy {
    void *disp;
} ISCoreDummy;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCore_CBDummy(ISCoreDummy *c) __asm__("FUN_0002dbd0");

int sISCore_CBDummy(ISCoreDummy *c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        CDispatcher_SendError2Router(c->disp, "sISCore_CBDummy(): dummy GCF CALL called.");
    }
    return ret;
}
