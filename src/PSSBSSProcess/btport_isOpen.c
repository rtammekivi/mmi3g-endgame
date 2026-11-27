/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btport.h"

int btport_isOpen(struct btport *p) __asm__("FUN_0820b894");

int btport_isOpen(struct btport *p)
{
    if (p == 0)
        return 3;
    return (p->state > 1) * 2;
}
