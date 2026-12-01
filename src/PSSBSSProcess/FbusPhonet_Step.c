/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "fbusphonet.h"

void *memcpy(void *d, const void *s, unsigned int n) __asm__("FUN_08047040");
int FbusPhonet_Error(struct FbusPhonet *p, unsigned char code) __asm__("FUN_080c3438");

extern const unsigned char fbusphonet_req1[] __asm__("d_082e3a4c");
extern const unsigned char fbusphonet_req2[] __asm__("d_082e3a54");
extern const unsigned char fbusphonet_reqState[16] __asm__("d_082e3a60");
extern const unsigned char fbusphonet_reqEntry[24] __asm__("d_082e3a70");

int FbusPhonet_Step(struct FbusPhonet *p) __asm__("FUN_080c3468");

static int sFbusPhonet_SendReq1(struct FbusPhonet *p)
{
    int ret;

    if (p == 0)
        ret = 0x102;
    else if (FbusPhonet_Write(p, fbusphonet_req1, 7) != 0)
        ret = 5;
    else {
        p->phase = 0;
        ret = 0;
    }
    return ret;
}

static int sFbusPhonet_SendReq2(struct FbusPhonet *p)
{
    int ret;

    if (p == 0)
        ret = 0x102;
    else if (FbusPhonet_Write(p, fbusphonet_req2, 12) != 0)
        ret = 5;
    else {
        p->phase = 0;
        ret = 0;
    }
    return ret;
}

static int sFbusPhonet_SendState(struct FbusPhonet *p)
{
    int ret;
    unsigned char buf[16];

    memcpy(buf, fbusphonet_reqState, 16);
    if (p == 0)
        ret = 0x102;
    else {
        buf[11] = p->state;
        if (FbusPhonet_Write(p, buf, 16) != 0)
            ret = 5;
        else {
            p->phase = 3;
            ret = 0;
        }
    }
    return ret;
}

static int sFbusPhonet_SendEntry(struct FbusPhonet *p)
{
    int ret;
    unsigned char buf[24];

    memcpy(buf, fbusphonet_reqEntry, 24);
    if (p == 0)
        ret = 0x102;
    else {
        buf[15] = p->state;
        buf[20] = p->index / 256;
        buf[21] = p->index % 256;
        if (FbusPhonet_Write(p, buf, 24) != 0)
            ret = 5;
        else {
            p->index++;
            if (p->index <= p->count)
                p->phase = 2;
            else
                p->phase = 3;
            ret = 0;
        }
    }
    return ret;
}

static int sFbusPhonet_Send(struct FbusPhonet *p)
{
    if (p == 0)
        return 0x102;
    switch (p->req) {
    case 0:
        return 0;
    case 1:
        return sFbusPhonet_SendReq1(p);
    case 2:
        return sFbusPhonet_SendReq2(p);
    case 3:
        return sFbusPhonet_SendState(p);
    case 4:
        return sFbusPhonet_SendEntry(p);
    }
    return 4;
}

int FbusPhonet_Step(struct FbusPhonet *p)
{
    if (p == 0)
        return 0x102;
    switch (p->phase) {
    case 1:
        return sFbusPhonet_Send(p);
    case 4:
        return FbusPhonet_Error(p, 1);
    case 5:
        return FbusPhonet_Error(p, 2);
    case 0:
    case 2:
    case 3:
        return 0;
    }
    return 0x104;
}
