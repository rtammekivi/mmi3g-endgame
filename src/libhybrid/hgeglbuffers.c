#include <string.h>
#include "hgegli.h"

extern void hgeglWindowSize(HGEGLSurface *sf, int *w, int *h);
extern void hgeglPixmapSize(const int *pixmap, int *w, int *h);
extern int hgeglPixmapAttach(HGEGLSurface *sf, int on);
extern void hgeglPixmapChannels(int *a, HGEGLSurface *sf, HGEGLState *s);

int hgeglSurfaceBuffers(HGEGLSurface *sf, int on, HGEGLState *s)
{
    int attrs[29];
    int w = 0, h = 0;
    int cap, changed;
    int n0, n1, n2, n3;
    int ok;
    void *p0, *p1, *p2;

    switch (sf->type) {
    case 0:
        if (hgeglValidWindow(sf->window) == 0)
            return 0;
        hgeglWindowSize(sf, &w, &h);
        break;
    case 2: {
        void *pm = sf->u4c.pixmap;
        if (hgeglValidPixmap(pm) == 0)
            return 0;
        hgeglPixmapSize(pm, &w, &h);
        break;
    }
    default:
        w = sf->unk08;
        h = sf->unk0c;
        break;
    }
    cap = hgeglConfigMaxSize(sf->config, s);
    if (w > cap || h > cap)
        return 0;
    changed = 0;
    if (w != sf->unk08 || h != sf->unk0c)
        changed = 1;
    if (changed) {
        sf->unk08 = w;
        sf->unk0c = h;
        if (sf->unk2c != 0)
            vgiFreeTagged(hgeglTag(), sf->unk2c);
        sf->unk2c = 0;
        if (sf->unk30 != 0)
            vgiFreeTagged(hgeglTag(), sf->unk30);
        sf->unk30 = 0;
        if (sf->unk34 != 0)
            vgiFreeTagged(hgeglTag(), sf->unk34);
        sf->unk34 = 0;
    }
    hgeglConfigGet(attrs, sf->config, s);
    n0 = w * h * (attrs[7] >> 3);
    n1 = w * h * (attrs[14] >> 3);
    p0 = sf->unk2c;
    p1 = sf->unk30;
    n2 = w * h * (attrs[27] >> 3);
    p2 = sf->unk34;
    n3 = w * h * (attrs[0] + attrs[24]);
    if ((p0 == 0) & (n0 != 0))
        p0 = vgiAllocTagged(hgeglTag(), n0);
    if ((p1 == 0) & (n1 != 0))
        p1 = vgiAllocTagged(hgeglTag(), n1);
    if ((p2 == 0) & (n2 != 0)) {
        p2 = vgiAllocTagged(hgeglTag(), n2);
        if (p2 != 0)
            memset(p2, 0xff, n2);
    }
    ok = 0;
    if (((p0 != 0) | (n0 == 0)) && ((p1 != 0) | (n1 == 0)) && ((p2 != 0) | (n2 == 0)) &&
        (!changed || hgeglPixmapAttach(sf, on) != 0 || n3 == 0))
        ok = 1;
    if (!ok) {
        if (p0 != 0) {
            vgiFreeTagged(hgeglTag(), p0);
            p0 = 0;
        }
        if (p1 != 0) {
            vgiFreeTagged(hgeglTag(), p1);
            p1 = 0;
        }
        if (p2 != 0) {
            vgiFreeTagged(hgeglTag(), p2);
            p2 = 0;
        }
        sf->unk08 = 0;
        sf->unk0c = 0;
    }
    sf->unk2c = p0;
    sf->unk30 = p1;
    sf->unk34 = p2;
    return ok;
}

void hgeglSurfaceFormat(int *fmt, HGEGLSurface *sf, const int *attrs, HGEGLState *s)
{
    int *b;

    fmt[0] = sf->unk08;
    fmt[1] = sf->unk0c;
    b = fmt + 16;
    b[5] = attrs[0] >> 3;
    fmt[11] = (int)sf->buffer;
    fmt[12] = sf->stride;
    b[6] = attrs[7] >> 3;
    b[1] = (int)sf->unk2c;
    b[3] = (sf->unk08 * attrs[7]) >> 3;
    b[7] = attrs[14] >> 3;
    b[2] = (int)sf->unk30;
    b[4] = (sf->unk08 * attrs[14]) >> 3;
    fmt[13] = (int)sf->unk34;
    fmt[14] = (sf->unk08 * attrs[27]) >> 3;
    fmt[2] = attrs[4];
    fmt[3] = attrs[3];
    fmt[4] = attrs[2];
    fmt[5] = attrs[1];
    fmt[6] = attrs[24];
    fmt[15] = sf->alphaFormat;
    fmt[16] = sf->colorSpace;
    if (sf->type == 1 && sf->flags.unk12 != 0) {
        int v;
        fmt[9] = 0;
        v = attrs[2];
        fmt[8] = v;
        v += attrs[3];
        fmt[7] = v;
        fmt[10] = v + attrs[4];
    } else {
        int v = attrs[0] - attrs[4];
        fmt[7] = v;
        v -= attrs[3];
        fmt[8] = v;
        v -= attrs[2];
        fmt[9] = v;
        fmt[10] = v - attrs[1];
    }
    if (attrs[4] == 0)
        fmt[7] = attrs[4];
    if (attrs[3] == 0)
        fmt[8] = attrs[3];
    if (attrs[2] == 0)
        fmt[9] = attrs[2];
    if (attrs[1] == 0)
        fmt[10] = attrs[1];
    if (!(sf->type == 1 && sf->flags.owner != 0))
        hgeglPixmapChannels(fmt, sf, s);
}
