/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciCmdReq {
    char pad0[0x39];
    unsigned char flags;
};

int bt_hciCmdSubmit(struct bt_hciCmdReq *r) __asm__("FUN_081f10d8");

int bt_hciCmdSubmitFlush(struct bt_hciCmdReq *r) __asm__("FUN_081f11d0");

int bt_hciCmdSubmitFlush(struct bt_hciCmdReq *r)
{
    r->flags = 2;
    return bt_hciCmdSubmit(r);
}
