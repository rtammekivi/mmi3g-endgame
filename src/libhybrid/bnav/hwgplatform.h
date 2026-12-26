#ifndef HWGPLATFORM_H
#define HWGPLATFORM_H

#include "hwg.h"
#include "hwgdisplay.h"

struct HWGPlatform {
    void *ctx;
    int unk04;
    int refs;
    void *impl;
    void *fonts;
    void *gl;
    HWGContextImpl *current;
    HWGSurface *surface;
    HWGDisplay *displays[2];
    HWGImageBackend *backend;
    void *imageLib;
    void *queue;
};

#endif
