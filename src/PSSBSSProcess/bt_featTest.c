/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

extern const unsigned char bt_bitMask[8] __asm__("d_08386f14");

int bt_featTest(unsigned char bit) __asm__("FUN_081f1080");

int bt_featTest(unsigned char bit)
{
    unsigned char m[8];

    memcpy(m, bt_bitMask, 8);
    if (bit > 63)
        return 0;
    return (bt_glob.feat[bit >> 3] & m[bit & 7]) != 0;
}
