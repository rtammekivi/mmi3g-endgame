#include "scp.h"

typedef struct ISSpmDummy {
    int a;
    void *disp;
} ISSpmDummy;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISSpm_CbDummy(ISSpmDummy *c) __asm__("FUN_00033028");

int sISSpm_CbDummy(ISSpmDummy *c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        CDispatcher_SendError2Router(c->disp, "sISSpm_CbDummy(): dummy GCF CALL called.");
    }
    return ret;
}
