/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "audiomatrix.h"

int FUN_080f4444(void *c, void *msg, int type);

int AmxInChan_Put(void *c, char *body, unsigned int len, int type) __asm__("FUN_080f44ec");

int AmxInChan_Put(void *c, char *body, unsigned int len, int type)
{
    int ret = 0;
    struct AmxMsg *m;

    if (c == 0)
        ret = 1;
    else if (body == 0)
        ret = 1;
    else if ((unsigned int)(type - 99) > 1)
        ret = 1;
    else {
        m = (struct AmxMsg *)(body - sizeof(struct AmxMsg));
        if (m->len < len)
            ret = 1;
        else {
            m->len = len;
            ret = FUN_080f4444(c, body, type);
        }
    }
    return ret;
}
