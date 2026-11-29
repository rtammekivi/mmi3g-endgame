/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

extern struct {
    unsigned char st;
    char pad1;
    unsigned short handle;
} bt_scoState __asm__("d_083d6efc");
extern unsigned short bt_scoF26 __asm__("d_083d6f0e");
extern struct bt_sco bt_sco1 __asm__("d_083d6ee8");

struct bt_sco *bt_scoAlloc(void) __asm__("FUN_081f1768");
struct bt_sco *bt_scoAlloc(void)
{
    struct bt_sco *s = 0;
    if (bt_scoState.st == 0) {
        unsigned short *h;
        bt_scoF26 = 0x80;
        h = &bt_scoState.handle;
        __asm__("" : "+r"(h));
        *h = 0x852;
        s = &bt_sco1;
    }
    return s;
}
