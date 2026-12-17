/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

void *MemMgr_Calloc(void *mm, unsigned int size, int flags);

int sAmxOutputChannel_MsgAlloc(struct AmxOutChan *c, int type, char **body, unsigned int len) __asm__("FUN_080f5a64");

int sAmxOutputChannel_MsgAlloc(struct AmxOutChan *c, int type, char **body, unsigned int len)
{
    int ret = 0;
    struct AmxMsg *m;

    if (c == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if (StarRec_PAL_MutexWait(c->matrix->mutex) != 0)
        ret = 2;
    else {
        m = MemMgr_Calloc(c->matrix->memmgr, len + sizeof(struct AmxMsg), 0);
        if (m == 0)
            ret = 6;
        if (StarRec_PAL_MutexSignal(c->matrix->mutex) != 0)
            ret = 2;
        if (ret == 0 && m != 0) {
            m->owner = 0;
            m->type = type;
            m->release = 0;
            m->arg = 0;
            m->state = 1;
            m->len = len;
            *body = (char *)(m + 1);
        }
    }
    return ret;
}
