/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

void *MemMgr_Calloc(void *mm, unsigned int size, int flags);

int sAmxInputChannel_MsgAlloc(struct AmxInChan *c, int type, AmxReleaseFn release, void *arg, char **body, unsigned int len) __asm__("FUN_080f42d8");

int sAmxInputChannel_MsgAlloc(struct AmxInChan *c, int type, AmxReleaseFn release, void *arg, char **body, unsigned int len)
{
    int ret = 0;
    char *p;
    struct AmxMsg *m;

    if (c == 0)
        ret = 1;
    else if (c->matrix == 0)
        ret = 1;
    else if (c->matrix->memmgr == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else {
        p = MemMgr_Calloc(c->matrix->memmgr, c->prefix + len + sizeof(struct AmxMsg), 0);
        if (p == 0)
            ret = 6;
        else {
            m = (struct AmxMsg *)(p + c->prefix);
            m->state = 1;
            m->len = len;
            m->owner = c;
            m->prefix = c->prefix;
            m->type = type;
            m->release = (unsigned int)release;
            m->arg = (unsigned int)arg;
            *body = (char *)(m + 1);
        }
    }
    return ret;
}
