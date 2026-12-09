#include "vgi.h"

extern void vgiChainFree(void *p);

typedef struct VGIRefObj {
    int refs;
    char pad[60];
    int unk40;
    void *chain;
} VGIRefObj;

void vgiRefRelease(VGIRefObj *o)
{
    if (--o->refs == 0) {
        vgiChainFree(o->chain);
        vgiFreeTagged(VGI_QUEUE_TAG, o);
    }
}
