#include "vgi.h"

extern void vgiPathReset(void *p);

void vgiPathInit(VGIPath *p, int caps)
{
    p->numSegments = 0;
    p->unk30 = 0;
    p->caps = caps & 0xfff;
    vgiPathReset(p);
}
