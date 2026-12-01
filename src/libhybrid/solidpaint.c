#include "a2dg.h"

void A2DGSolidPaint_setColor(A2DGPaint *p, int argb)
{
    vgSetColor(p->paint, (argb << 8) | ((argb >> 24) & 0xff));
}

int A2DGSolidPaint_getColor(A2DGPaint *p)
{
    unsigned rgba = vgGetColor(p->paint);
    unsigned a = rgba << 24;

    return a | (rgba >> 8);
}
