#include "vgi.h"

void vgiFreeQueued(void *p)
{
    vgiFreeTagged(VGI_QUEUE_TAG, p);
}
