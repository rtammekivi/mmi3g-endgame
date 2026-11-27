/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btmgr.h"

unsigned int StarRec_PAL_strlen(const char *s) __asm__("FUN_080468d0");
int bt_setName(const char *name, unsigned char len) __asm__("FUN_081f0488");

int btmgr_setLocalName(const char *name) __asm__("FUN_082026ac");

int btmgr_setLocalName(const char *name)
{
    int ret = 0;

    if (btmgr.busy != 0)
        return 2;
    if (name == 0)
        return 3;
    if (StarRec_PAL_strlen(name) > 0xf7)
        return 3;
    if (bt_setName(name, StarRec_PAL_strlen(name) + 1) != 0)
        ret = 5;
    return ret;
}
