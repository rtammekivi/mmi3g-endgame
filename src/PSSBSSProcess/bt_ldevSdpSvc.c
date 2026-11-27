/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

struct bt_sdpRes {
    struct dl dl;
    struct bt_lnk *lnk;
    unsigned char type;
    char padd[3];
    unsigned char *data;
};

struct bt_ldev *bt_ldevFind(unsigned char *addr) __asm__("FUN_081ef764");
int sdp_deLen(unsigned char *p, unsigned short *hl) __asm__("FUN_081fa344");

void bt_ldevSdpSvc(struct bt_sdpRes *r) __asm__("FUN_081efdcc");

void bt_ldevSdpSvc(struct bt_sdpRes *r)
{
    struct bt_ldev *d;
    unsigned short hl;
    unsigned short uuid = 0;
    unsigned char *p;
    int rem;
    int n;

    if (r->data == 0 || r->lnk == 0 || r->type != 6)
        return;
    d = bt_ldevFind(r->lnk->addr);
    if (d == 0 || (*r->data & 0x30) != 0x30)
        return;
    rem = sdp_deLen(r->data, &hl);
    p = r->data + hl;
    while (rem) {
        n = sdp_deLen(p, &hl);
        if (n == 2 && (*p & 0xf8) == 0x18) {
            uuid = be16_get(p + hl);
            if (uuid > 0x10ff)
                break;
        }
        p += hl + n;
        rem -= hl + n;
    }
    if (uuid <= 0x10ff)
        return;
    n = 4;
    for (rem = 4; rem; rem--) {
        if (d->svc[rem - 1] == uuid)
            break;
        if (d->svc[rem - 1] == 0)
            n = rem;
    }
    if (rem == 0 && n != 4)
        d->svc[n - 1] = uuid;
}
