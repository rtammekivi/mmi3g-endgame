/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "btstack.h"

void bt_hciNameChanged(void) __asm__("FUN_081ebee8");

int bt_setName(unsigned char *name, unsigned char len) __asm__("FUN_081f0488");

int bt_setName(unsigned char *name, unsigned char len)
{
    if (len > 249 || (len && (name == 0 || name[len - 1])))
        return 18;
    bt_glob.name = name;
    bt_glob.nameLen = len;
    bt_hciNameChanged();
    return 0;
}
