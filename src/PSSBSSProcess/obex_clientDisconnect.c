/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"
#include "obexreg.h"

int bt_l2Disconnect(void *ch) __asm__("FUN_081f3dbc");
int obex_clientRelease(struct obex_creg *c) __asm__("FUN_081e6870");

int obex_clientDisconnect(struct obex_creg *c) __asm__("FUN_081e6c50");

int obex_clientDisconnect(struct obex_creg *c)
{
    int ret;

    switch (c->r.state) {
    case 5:
    case 6:
        bt_l2Disconnect(c->r.f4);
        goto closing;
    case 3:
    case 4:
        c->r.state = 1;
    case 1:
        break;
    default:
        goto bad;
    }
    ret = 4;
    if (c->fb4 != 0) {
        ret = obex_clientRelease(c);
        if (ret != 0) {
closing:
            c->r.state = 7;
            ret = 2;
        }
    }
    return ret;
bad:
    return 4;
}
