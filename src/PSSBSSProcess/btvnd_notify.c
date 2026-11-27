/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btvnd.h"

void btvnd_notify(unsigned char ev)
{
    if (btvnd_cb != 0)
        btvnd_cb(ev);
}
