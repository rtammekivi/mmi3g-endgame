/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "enumtab.h"

extern const struct enumtab telTypeTab[] __asm__("d_082bc7a4");

int GCFStrArray_Add(void *a, const char *s) __asm__("FUN_08047c10");

int VCardDyn_TelTypeToStrArray(int mask, void *arr) __asm__("FUN_080a0a60");

int VCardDyn_TelTypeToStrArray(int mask, void *arr)
{
    int err = 0;
    int i = 0;

    if (arr == 0)
        err = 1;
    else
        for (; (telTypeTab[i].name != 0) & !err; i++)
            if ((telTypeTab[i].val & mask) != 0 && GCFStrArray_Add(arr, telTypeTab[i].name) != 0)
                err = 1;
    return err;
}
