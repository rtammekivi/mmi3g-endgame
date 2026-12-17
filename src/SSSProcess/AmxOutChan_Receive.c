/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int MsgQueue_ReceiveMsg(void *q, char **msg);

int AmxOutChan_Receive(struct AmxOutChan *c, int *type, char **body, unsigned int *len) __asm__("FUN_080f5c08");

int AmxOutChan_Receive(struct AmxOutChan *c, int *type, char **body, unsigned int *len)
{
    int ret = 0;
    char *msg = 0;
    struct AmxMsg *m;

    if (c == 0)
        ret = 1;
    else if (type == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if (len == 0)
        ret = 1;
    else if (MsgQueue_ReceiveMsg(c->queue, &msg) != 0)
        ret = 2;
    else {
        m = (struct AmxMsg *)(msg - sizeof(struct AmxMsg));
        *type = m->f0[3];
        *len = m->len;
        *body = msg;
    }
    return ret;
}
