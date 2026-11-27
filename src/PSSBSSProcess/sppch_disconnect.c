/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "sppch.h"

int sppch_sniff(unsigned char idx) __asm__("FUN_081e8558");
int sppch_l2Disconnect(void *l) __asm__("FUN_081f3dbc");
int sppch_rfCancel(void *p, int h, int reason, int f) __asm__("FUN_081f0674");

int sppch_disconnect(unsigned char idx) __asm__("FUN_081e86ec");

int sppch_disconnect(unsigned char idx)
{
    int ret = 1;
    unsigned char st;

    if (sppch.ch[idx].f5 == 19)
        sppch_sniff(idx);
    st = sppch.ch[idx].state;
    if (st > 4) {
        ret = sppch_l2Disconnect(sppch.ch[idx].f124);
        if (ret != 2)
            ret = 1;
        else
            sppch.ch[idx].state = 10;
    } else if (st > 1) {
        ret = sppch_rfCancel(sppch.ch[idx].f1a8, sppch.ch[idx].f1a4, 19, 0);
        if (ret != 19) {
            sppch.ch[idx].state = 0;
            sppch.ch[idx].inuse = 0;
            sppch.ch[idx].f8 = 0;
            sppch.ch[idx].f240(&sppch.ch[idx].evt);
        }
    }
    return ret;
}
