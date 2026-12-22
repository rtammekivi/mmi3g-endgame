/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse -fno-omit-frame-pointer */
#include "gdmres.h"

int GdmRes_SetEvent(struct GdmRes *res, int event)
{
    if (res == 0 || res->magic != 0x473a2d29)
        return 3;
    if (res->ready == 0)
        return 3;
    if (res->result != -1)
        return 16;
    if (event > res->nevents || event < 0)
        return 15;
    res->result = event;
    return 0;
}
