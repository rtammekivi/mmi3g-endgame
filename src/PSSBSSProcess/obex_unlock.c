/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obex.h"

extern unsigned char obex_lockDepth __asm__("d_083d4e58");

void obex_unlock(void)
{
    obex_lockDepth--;
}
