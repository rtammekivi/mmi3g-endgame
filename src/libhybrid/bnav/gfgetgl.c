#include "gf.h"

extern void *hglGetFunctions(void);

void *hgfGetGL(HGFPlatform *p)
{
    return hglGetFunctions();
}
