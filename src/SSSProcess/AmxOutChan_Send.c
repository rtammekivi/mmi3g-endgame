/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AmxOutChan_Send(struct AmxOutChan *c, void *msg, int type) __asm__("FUN_080f5c70");

int AmxOutChan_Send(struct AmxOutChan *c, void *msg, int type)
{
    int ret = 0;

    if (c == 0)
        ret = 1;
    else if (msg == 0)
        ret = 1;
    else if ((unsigned int)(type - 99) > 1)
        ret = 1;
    else if (MsgQueue_SendMsg(c->queue, msg, type) != 0)
        ret = 2;
    return ret;
}
