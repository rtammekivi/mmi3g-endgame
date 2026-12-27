#include "swdl/CSwdlFlash.hpp"
#include "swdl/SwdlAssert.hpp"

CSwdlFlash::~CSwdlFlash()
{
    if (sNumFlashes > 0)
    {
        --sNumFlashes;
    }
}

UInt32 CSwdlFlash::getSectorSize()
{
    if (sSectorSize == 0)
    {
        readArrayInfo();
#line 97
        HB_CHEAP_VERIFY(sSectorSize != 0);
    }
    return sSectorSize;
}

UInt32 CSwdlFlash::getFlashSize()
{
    if (sFlashSize == 0)
    {
        readArrayInfo();
#line 108
        HB_CHEAP_VERIFY(sFlashSize != 0);
    }
    return sFlashSize;
}
