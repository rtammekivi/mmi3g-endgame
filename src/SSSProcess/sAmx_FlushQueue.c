/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int FUN_080f320c(struct AmxMatrix *m, char *body);

int sAmx_FlushQueue(struct AmxMatrix *m, void *q) __asm__("FUN_080f330c");

int sAmx_FlushQueue(struct AmxMatrix *m, void *q)
{
    int ret = 0;
    int i;
    struct MsgQueueStatus st;
    char *msg = 0;

    memset(&st, 0, sizeof(st));
    if (m == 0)
        ret = 1;
    else if (q == 0)
        ret = 1;
    else if (MsgQueue_GetStatus(q, &st) != 0)
        ret = 2;
    else if (st.count != 0) {
        for (i = 0; i < st.count && ret == 0; i++) {
            if (MsgQueue_ReceiveMsg(q, &msg) != 0)
                ret = 2;
            else
                ret = FUN_080f320c(m, msg);
        }
    }
    return ret;
}
