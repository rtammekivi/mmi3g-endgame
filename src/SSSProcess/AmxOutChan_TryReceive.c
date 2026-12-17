/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int AmxOutChan_TryReceive(struct AmxOutChan *c, int *type, char **body, unsigned int *len) __asm__("FUN_080f5b6c");

int AmxOutChan_TryReceive(struct AmxOutChan *c, int *type, char **body, unsigned int *len)
{
    int ret = 0;
    struct MsgQueueStatus st;
    char *msg = 0;
    struct AmxMsg *m;

    memset(&st, 0, sizeof(st));
    if (c == 0)
        ret = 1;
    else if (type == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if (len == 0)
        ret = 1;
    else if (MsgQueue_GetStatus(c->queue, &st) != 0)
        ret = 2;
    else if (st.count != 0) {
        if (MsgQueue_ReceiveMsg(c->queue, &msg) != 0)
            ret = 2;
        else {
            m = (struct AmxMsg *)(msg - sizeof(struct AmxMsg));
            *type = m->type;
            *len = m->len;
            *body = msg;
        }
    } else {
        *type = 0;
        *len = 0;
        *body = 0;
    }
    return ret;
}
