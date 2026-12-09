#include "vgi.h"

extern int hgHeapField134(void *h);

int vgiFenceSync(void **p)
{
    if (hgHeapField134(*p) == 0)
        return 0;
    vgiFenceWait(*p);
    return 1;
}
