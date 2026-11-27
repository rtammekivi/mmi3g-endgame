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

int bt_setCodService(unsigned int svc) __asm__("FUN_081f1050");

int bt_setCodService(unsigned int svc)
{
    unsigned int old = bt_hciCod.service | bt_hciCod.device;

    bt_hciCod.service = svc;
    if (old != (svc | bt_hciCod.device))
        bt_hciCodChanged();
    return 0;
}
