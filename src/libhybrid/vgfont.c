#include "vgi.h"

typedef struct VGIHolderObj {
    int unk[6];
    void (*destroy)(struct VGIHolderObj *o);
} VGIHolderObj;

typedef struct VGIHolder {
    VGIHolderObj *obj;
} VGIHolder;

extern void *vgiChainOpsCreate(void);

static __inline__ int vgiFontOk(void *p)
{
    return p != 0;
}

void *vgiFontCreate(void)
{
    VGIHolder *h = vgiAllocTagged(VGI_QUEUE_TAG, 4);

    if (h == 0)
        return 0;
    h->obj = 0;
    h->obj = vgiChainOpsCreate();
    if (vgiFontOk(h->obj))
        return h;
    vgiFontDestroy(h);
    return 0;
}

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
