#include "vgi.h"

typedef struct VGIHolderObj {
    int unk[6];
    void (*destroy)(struct VGIHolderObj *o);
} VGIHolderObj;

typedef struct VGIHolder {
    VGIHolderObj *obj;
} VGIHolder;

void vgiFontDestroy(void *font)
{
    VGIHolder *h = font;

    if (h->obj != 0)
        h->obj->destroy(h->obj);
    vgiFreeTagged(VGI_QUEUE_TAG, h);
}

int vgiHolderFirst(int *p)
{
    return *p;
}
