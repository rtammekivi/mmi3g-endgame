#include "scp.h"

typedef struct ISRecognizerDummy {
    int a;
    void *disp;
} ISRecognizerDummy;

int CDispatcher_SendError2Router(void *d, const char *text);
int sISRecognizer_CbDummy(ISRecognizerDummy *c) __asm__("FUN_00034628");

int sISRecognizer_CbDummy(ISRecognizerDummy *c)
{
    int ret = 0;

    if (c == NULL) {
        ret = 1;
    } else {
        CDispatcher_SendError2Router(c->disp, "sISRecognizer_CbDummy(): dummy GCF CALL called.");
    }
    return ret;
}
