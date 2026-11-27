/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "opp.h"

unsigned opp_findConn(const char *addr) __asm__("FUN_081de96c");

unsigned opp_findConn(const char *addr)
{
    unsigned i;
    unsigned found = 1;

    for (i = 0; i < 1 && found == 1; i++)
        if (opp_conns[i].state && StarRec_PAL_strcmp(addr, opp_conns[i].addr) == 0)
            found = i;
    return found;
}
