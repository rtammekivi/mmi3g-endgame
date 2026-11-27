/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

struct bt_hciOp {
    char pad0[0x1c];
    void (*cb)(void *ev);
};

void bt_memset(void *d, int c, int n) __asm__("FUN_081d5c7c");
void bt_memcpy(void *d, const void *s, int n) __asm__("FUN_081d5c38");
struct bt_hciOp *bt_hciFindOp(unsigned char ev, unsigned char *p) __asm__("FUN_081ec354");

void bt_hciReturnKeys(int len, unsigned char *p) __asm__("FUN_081f2cdc");

void bt_hciReturnKeys(int len, unsigned char *p)
{
    unsigned char op[3];
    unsigned short off;

    bt_memset(op, 0, 3);
    for (off = 0; off < (unsigned int)(p[0] * 22); off += 22) {
        bt_memcpy(bt_glob.lkAddr, p + off + 1, 6);
        bt_memcpy(bt_glob.lkKey, p + off + 7, 16);
        bt_glob.f31 = 0;
        bt_glob.f30 = 48;
        bt_hciFindOp(14, op)->cb(&bt_glob.f30);
    }
}
