#include "gf.h"

extern void *hglGetFunctions(void);

void *hgfGetGL(HGFPlatform *p)
{
    if (p->mode == 1)
        return hglGetFunctions();
    return 0;
}
