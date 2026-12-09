#include "scp.h"

typedef struct ISPrompterDummy {
    int a;
    void *disp;
} ISPrompterDummy;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISPrompter_CbDummy(ISPrompterDummy *c) __asm__("FUN_00033918");

int sISPrompter_CbDummy(ISPrompterDummy *c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        CDispatcher_SendError2Router(c->disp, "sISPrompter_CbDummy(): dummy GCF CALL called.");
    }
    return ret;
}
