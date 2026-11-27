/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "sdp.h"

extern unsigned char sdpc_defAttrs[] __asm__("d_083e5de6");

int sdp_reqValid(unsigned char type, void *p, unsigned short len, void *attrs, unsigned char nattr, unsigned char cont) __asm__("FUN_081fa680");
int sdpc_send(struct bt_sdpSrv *s) __asm__("FUN_081f8574");

int sdpc_request(struct bt_sdpReq *r, unsigned char cont) __asm__("FUN_081f86f8");

int sdpc_request(struct bt_sdpReq *r, unsigned char cont)
{
    int ret;

    if (r && cont == 0) {
        r->f1c = sdpc_defAttrs;
        r->f20 = 1;
    }
    if (r == 0 || r->srv == 0 || r->cb == 0 || r->f10 == 0 || r->f14 == 0 || cont > 1)
        return 18;
    if (cont == 1 && (r->f1c == 0 || r->f20 < 2 || r->f20 > 17))
        return 18;
    if (dl_contains(&r->srv->reqs, &r->link) || r->srv->cur == r)
        return 1;
    if (r->type != 2 && r->type != 4 && r->type != 6)
        return 21;
    if (sdp_reqValid(r->type, r->f10, r->f14, r->f1c, r->f20, cont) == 0)
        return 18;
    if (r->srv->state != 3)
        return 17;
    if (cont == 0)
        dl_insertTail(&r->srv->reqs, &r->link);
    else
        dl_insertHead(&r->srv->reqs, &r->link);
    if (r->srv->cur)
        return 2;
    ret = sdpc_send(r->srv);
    if (ret != 2)
        r->srv->cur = 0;
    return ret;
}
