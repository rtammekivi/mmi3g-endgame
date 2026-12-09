#include "scp.h"

typedef struct ISGcfGdmDummy {
    int a;
    void *disp;
} ISGcfGdmDummy;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISGcfGdm_CbDummy(ISGcfGdmDummy *c) __asm__("FUN_00032764");

int sISGcfGdm_CbDummy(ISGcfGdmDummy *c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        CDispatcher_SendError2Router(c->disp, "sISGcfGdm_CbDummy(): dummy GCF CALL called.");
    }
    return ret;
}
