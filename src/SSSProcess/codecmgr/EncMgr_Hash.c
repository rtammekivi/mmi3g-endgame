/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "encodermgr.h"

int EncMgr_Hash(const char *name) __asm__("FUN_0809eafc");

int EncMgr_Hash(const char *name)
{
    int hash = 0;

    if (name != 0) {
        while (*name != 0) {
            hash = hash * 131 + *name;
            name++;
        }
    }
    return hash;
}
