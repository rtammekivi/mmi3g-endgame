#include "hwgplatform.h"

extern void hgFontManagerDestroy(void *m);
extern void hgfDestroy(void *p);

void HWGPlatform_destroy(HWGPlatform *p)
{
    if (p->impl != 0)
        hgFontManagerDestroy(p->impl);
    if (p->fonts != 0)
        hgFontManagerDestroy(p->impl);
    if (p->gl != 0)
        hgfDestroy(p->gl);
    if (p->imageLib != 0)
        p->backend->destroy(p->imageLib);
    hgObjectDone(p);
    hgFree(p->ctx, p);
}

void *hwgPlatformImpl(HWGPlatform *p)
{
    return p->impl;
}

void *hwgPlatformFonts(HWGPlatform *p)
{
    return p->fonts;
}
