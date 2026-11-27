/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "btcore.h"

struct bt_hciCmdSt {
    char pad0[0x38];
    int busy;
};

extern struct bt_hciCmdSt bt_hciCmdSt __asm__("d_083d8e68");

void bt_hciSend(unsigned short op, unsigned char len) __asm__("FUN_081ecc70");

void bt_hciSend(unsigned short op, unsigned char len)
{
    bt_hciCmdSt.busy = 1;
    bt_glob.f20ec = op;
    bt_coreQueue(op, len, (struct bt_coreMsg *)&bt_glob.f58, 0);
}
