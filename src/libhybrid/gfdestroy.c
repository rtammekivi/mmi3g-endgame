#include "gf.h"

extern void hgfClose(gf_dev_t dev);

void hgfDestroy(HGFPlatform *p)
{
    if (p->dev != 0)
        hgfClose(p->dev);
    hgFree(p->ctx, p);
}

int hgfGetError(HGFPlatform *p)
{
    return p->error;
}
