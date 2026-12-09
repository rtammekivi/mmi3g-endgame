#include "scp.h"

typedef struct ISCommonDummy {
    int a;
    void *disp;
} ISCommonDummy;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISCommon_CbDummy(ISCommonDummy *c) __asm__("FUN_00031f18");

int sISCommon_CbDummy(ISCommonDummy *c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        CDispatcher_SendError2Router(c->disp, "sISCommon_CbDummy(): dummy GCF CALL called.");
    }
    return ret;
}
