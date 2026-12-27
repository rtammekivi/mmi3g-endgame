/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "fbusphonet.h"

int FbusPhonet_Init(struct FbusPhonet *p, void *notify, void *write, void *ctx, unsigned int mode)
    __asm__("FUN_080c3318");
int FbusPhonet_Check(struct FbusPhonet *p) __asm__("FUN_080c3362");
int FbusPhonet_GetPhase(struct FbusPhonet *p) __asm__("FUN_080c337a");
void FbusPhonet_ResetPhase(struct FbusPhonet *p) __asm__("FUN_080c3396");

int FbusPhonet_Init(struct FbusPhonet *p, void *notify, void *write, void *ctx, unsigned int mode)
{
    if (p == 0)
        return 0x102;
    if (notify == 0)
        return 0x102;
    if (write == 0)
        return 0x102;
    p->ctx = ctx;
    p->notify = notify;
    p->write = write;
    p->state = 5;
    p->byteState = 0;
    p->phase = 0;
    if (mode <= 1)
        p->mode = mode;
    else
        p->mode = 0;
    return 0;
}

int FbusPhonet_Check(struct FbusPhonet *p)
{
    if (p == 0)
        return 0x102;
    return 0;
}

int FbusPhonet_GetPhase(struct FbusPhonet *p)
{
    if (p == 0)
        return 0xff;
    return p->phase;
}

void FbusPhonet_ResetPhase(struct FbusPhonet *p)
{
    if (p != 0)
        p->phase = 0;
}

int FbusPhonet_Write(struct FbusPhonet *p, const void *data, int len)
{
    if (p == 0)
        return 0x102;
    if (p->write(data, len, p->ctx) != len)
        return 5;
    return 0;
}
