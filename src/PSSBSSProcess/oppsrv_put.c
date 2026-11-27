/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "oppsrv.h"

int oppsrv_put(struct oppsrv *p, void *data, unsigned short len)
{
    if (p == 0)
        return 0x50;
    p->ev.code = 4;
    p->ev.a = data;
    p->ev.b = len;
    switch (oppsrv_notify(p)) {
    case 0:
        if (p->st == 2)
            p->st = 1;
        break;
    case 1:
        switch (p->st) {
        case 0:
            oppsrv_ack(p);
            break;
        case 1:
            p->st = 2;
            break;
        }
        break;
    }
    return 0x20;
}

int oppsrv_getCb(void)
{
    return 0;
}
