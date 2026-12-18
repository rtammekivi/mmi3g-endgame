/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "saip.h"

struct AmxMsgChan {
    int f0;
    int f4;
    int (*release)(struct AmxMsgChan *c, void *msg);
};

void SAIPDevData_ReleaseAmxMsg(void *msg, struct AmxMsgChan *c) __asm__("FUN_080f7ca4");

void SAIPDevData_ReleaseAmxMsg(void *msg, struct AmxMsgChan *c)
{
    if (msg != 0)
        if (c != 0)
            c->release(c, msg);
}
