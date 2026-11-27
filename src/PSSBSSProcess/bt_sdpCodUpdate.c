/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciCod {
    unsigned char pending;
    char pad1[0x23];
    unsigned int service;
    unsigned int device;
    unsigned int cur;
};

extern struct bt_hciCod bt_hciCod __asm__("d_083d8e28");

void bt_hciCodChanged(void) __asm__("FUN_081ebe98");

void bt_sdpCodUpdate(void) __asm__("FUN_081fa0d0");

void bt_sdpCodUpdate(void)
{
    unsigned int old = bt_hciCod.device;
    struct dl *q;

    bt_hciCod.device = old & 0x2000;
    for (q = (&bt_glob.sdp.recs)->next; q != &bt_glob.sdp.recs; q = q->next)
        bt_hciCod.device |= ((struct bt_sdpRec *)q)->cod;
    if (bt_hciCod.device != old)
        bt_hciCodChanged();
}
