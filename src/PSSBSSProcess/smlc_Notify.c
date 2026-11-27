/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "smlc.h"

void smlc_Notify(unsigned char type, unsigned short arg)
{
    if (type == 14) {
        struct smlc_ev ev;

        ev.arg = arg;
        ev.type = type;
        ev.cb = smlc.cb;
        smlc.cb->notify(&ev);
    } else {
        smlc.ev.type = type;
        smlc.ev.arg = arg;
        smlc.ev.cb = smlc.cb;
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            smlc.flags |= 8;
        }
        smlc.cb->notify(&smlc.ev);
    }
}
