/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

int sdp_recValid(struct bt_sdpRec *r) __asm__("FUN_081fa184");
int dl_contains(struct dl *h, struct dl *n) __asm__("FUN_081ea17e");
void dl_append(struct dl *h, struct dl *n) __asm__("FUN_081ea116");
int bt_os_getTime(void) __asm__("FUN_081d5bd0");
void bt_sdpCodUpdate(void) __asm__("FUN_081fa0d0");
int bt_sdpDbTouch(void) __asm__("FUN_081f8c3c");

int sppch_sdpAdd(struct bt_sdpRec *r) __asm__("FUN_081fa20c");

int sppch_sdpAdd(struct bt_sdpRec *r)
{
    int ret = 1;
    int in;
    unsigned char i;

    if (r == 0 || !sdp_recValid(r))
        return 18;
    if ((in = dl_contains(&bt_glob.sdp.recs, &r->dl)) == 0) {
        dl_append(&bt_glob.sdp.recs, &r->dl);
        r->cod &= 0xffc000;
        r->handle = bt_glob.sdp.nextHandle;
        bt_glob.sdp.nextHandle++;
        r->time = bt_os_getTime();
        r->mask = in;
        r->mask1e = in;
        r->mask20 = in;
        for (i = 0; i < r->nattr; i++)
            r->attrs[i].mask = 0;
        bt_sdpCodUpdate();
        ret = bt_sdpDbTouch();
    }
    return ret;
}
