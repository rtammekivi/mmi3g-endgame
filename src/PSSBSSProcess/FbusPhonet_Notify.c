/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "fbusphonet.h"

extern const unsigned char fbusphonet_req1[] __asm__("d_082e3a4c");
extern const unsigned char fbusphonet_req2[] __asm__("d_082e3a54");

int FbusPhonet_SendReq(struct FbusPhonet *p) __asm__("FUN_080c33e0");

int FbusPhonet_SendReq(struct FbusPhonet *p)
{
    if (p->mode == 1)
        return FbusPhonet_Write(p, fbusphonet_req1, 7);
    return FbusPhonet_Write(p, fbusphonet_req2, 12);
}

int FbusPhonet_Notify(struct FbusPhonet *p, void *ev)
{
    if (p == 0)
        return 0x102;
    if (ev == 0)
        return 0x102;
    if (p->notify != 0)
        p->notify(ev, p->ctx);
    return 0;
}
