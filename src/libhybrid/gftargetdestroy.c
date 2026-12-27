#include "gf.h"

void hgfTargetDestroy(HGFDisplay *d, HGFTarget *t)
{
    hgFree(d->p->ctx, t);
}
