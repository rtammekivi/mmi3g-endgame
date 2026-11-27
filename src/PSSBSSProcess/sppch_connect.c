/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

int obex_linkConnect(struct obex_link *l) __asm__("FUN_081e7e04");

int sppch_connect(unsigned char idx) __asm__("FUN_081e84f0");

int sppch_connect(unsigned char idx)
{
    int ret = 1;

    if (idx > 1)
        return 18;
    if (sppch.ch[idx].state > 10) {
        if (sppch.ch[idx].f5 == 19)
            ret = 0;
        else {
            ret = obex_linkConnect(&sppch.ch[idx].link);
            if (ret == 2)
                sppch.ch[idx].f5 = 18;
            else if (ret == 19)
                sppch.ch[idx].f5 = 18;
        }
    }
    return ret;
}
