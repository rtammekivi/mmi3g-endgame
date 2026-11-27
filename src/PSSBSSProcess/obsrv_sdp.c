/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
#include "obsrv.h"

int obsrv_sdpRegister(void)
{
    obsrv_sdpRec.nattr = 5;
    obsrv_sdpRec.attrs = obsrv_sdpAttrs;
    obsrv_sdpRec.f10 = 0;
    return sppch_sdpAdd(&obsrv_sdpRec) == 0;
}

int obsrv_sdpUnregister(void)
{
    return sppch_sdpRemove(&obsrv_sdpRec) == 0;
}
