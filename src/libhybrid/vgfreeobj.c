#include "vgi.h"

void vgiFreeObj(void *p)
{
    vgiFreeTagged(VGI_QUEUE_TAG, p);
}
