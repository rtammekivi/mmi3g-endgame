/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obexlink.h"

unsigned char obex_feature(int n) __asm__("FUN_081f12cc");
int obex_l2MaxMode(void) __asm__("FUN_081f12b4");

void obex_linkSetMode(unsigned char mode) __asm__("FUN_081e7f38");

void obex_linkSetMode(unsigned char mode)
{
    obex_mgr.reqMode = mode;
    if (mode != 5) {
        if ((signed char)obex_feature(3) < 0) {
            if (obex_mgr.reqMode > 1) {
                if (obex_l2MaxMode() == 2)
                    obex_mgr.reqMode = 2;
                else if (obex_mgr.reqMode > 2 && (obex_feature(5) & 32) == 0)
                    obex_mgr.reqMode = 2;
            }
        } else
            obex_mgr.reqMode = 1;
    }
    obex_mgr.mode = obex_mgr.reqMode;
}
