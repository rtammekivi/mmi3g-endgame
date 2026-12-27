#include "hwgplatform.h"

void HWGPlatform_deinitDisplays(HWGPlatform *p)
{
    int i;

    for (i = 0; i < 2; i++) {
        HWGPlatform *q = (HWGPlatform *)(i * 4 + (int)p);

        if (q->displays[0] != 0) {
            hgObjectAbort(q->displays[0]);
            q->displays[0] = 0;
        }
    }
    if (p->queue != 0) {
        hgObjectAbort(p->queue);
        p->queue = 0;
    }
}
