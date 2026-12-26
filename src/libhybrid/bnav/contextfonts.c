#include "hwg.h"

void *HWGContextImpl_getPlatformFonts(HWGContextImpl *c)
{
    return hwgPlatformFonts(c->display->platform);
}
