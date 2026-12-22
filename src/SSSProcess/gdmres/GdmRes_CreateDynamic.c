/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_CreateStatic(struct GdmRes **res, const void *data) __asm__("FUN_080a83e4");
int GdmRes_Free(struct GdmRes *res) __asm__("FUN_080a8278");
int GdmRes_CreateDynamic(struct GdmRes **res, const void *data) __asm__("FUN_080a5070");

int GdmRes_CreateDynamic(struct GdmRes **res, const void *data)
{
    int ret = GdmRes_CreateStatic(res, data);

    if (ret == 0 && res != 0) {
        if ((*res)->startEvent == -1) {
            GdmRes_Free(*res);
            return 4;
        }
        (*res)->runState = 1;
        (*res)->f232 = 1;
        (*res)->f236 = 0;
    }
    return ret;
}
