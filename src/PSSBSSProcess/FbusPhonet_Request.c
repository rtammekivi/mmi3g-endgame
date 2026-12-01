/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -nopad */
#include "fbusphonet.h"

int FbusPhonet_Request(struct FbusPhonet *p, struct FbusPhonetEvent *msg) __asm__("FUN_080c3608");

static __inline__ int FbusPhonet_SetReq(struct FbusPhonet *p, unsigned char req)
{
    if (p == 0)
        return 0x102;
    p->req = req;
    return 0;
}

int FbusPhonet_Request(struct FbusPhonet *p, struct FbusPhonetEvent *msg)
{
    if (p == 0)
        return 0x102;
    if (msg == 0)
        return 0x102;
    if (p->phase != 0)
        return 1;
    p->phase = 1;
    switch (msg->type) {
    case 1:
        return FbusPhonet_SetReq(p, 1);
    case 2:
        return FbusPhonet_SetReq(p, 2);
    case 3: {
        unsigned char state = msg->u.code;

        p->req = 3;
        if (FbusPhonet_SetState(p, state) != 0) {
            p->phase = 5;
            return 4;
        }
        return 0;
    }
    case 4: {
        int first = msg->first;
        int last = msg->last;
        unsigned char state = msg->u.code;

        if (first > last || first <= 0) {
            p->phase = 5;
            return 0;
        }
        __asm__ volatile ("" : : "r"(msg));
        if (FbusPhonet_SetState(p, state) != 0) {
            p->phase = 5;
            return 4;
        }
        p->index = first;
        p->count = last;
        p->req = 4;
        return 0;
    }
    }
    p->phase = 5;
    return 4;
}
