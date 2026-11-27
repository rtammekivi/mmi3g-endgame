/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"
#include "byteorder.h"

extern unsigned char bt_hciStatus __asm__("d_083d6d9d");
extern unsigned short bt_lastErr __asm__("d_083d8e58");

void bt_hciPinCmdDone(unsigned char ev, int len, unsigned char *p) __asm__("FUN_081f3830");

void bt_hciPinCmdDone(unsigned char ev, int len, unsigned char *p)
{
    unsigned int op = 0;
    struct bt_glob *g = &bt_glob;

    switch (ev) {
    case 14:
        op = le16_get(p + 1);
        p += 3;
        break;
    case 15:
        op = le16_get(p + 2);
        break;
    default:
        goto out;
    }
    bt_hciStatus = *p;
out:
    if (bt_lastErr == op) {
        bt_lastErr = 0;
        g->f164(3);
    }
}
