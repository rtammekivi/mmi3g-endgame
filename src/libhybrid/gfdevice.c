#include <string.h>
#include <stdio.h>
#include "gf.h"

static __inline__ int hgfStartsWith(const char *s, const char *prefix)
{
    return strstr(s, prefix) == s;
}

static int hgfOpen(void *unused, gf_dev_t *dev, int *mode)
{
    gf_dev_info_t info;
    int r;

    r = gf_dev_attach(dev, 0, &info);
    if (r != 0)
        return r;
    r = hgfInit();
    if (r != 0) {
        gf_dev_detach(*dev);
        *dev = 0;
        return r;
    }
    if (hgfStartsWith(info.name, "nv")) {
        *mode = 1;
        puts("Using NVIDIA driver");
    } else if (hgfStartsWith(info.name, "TI Jacinto")) {
        *mode = 2;
        puts("Using TI Jacinto driver");
    } else {
        *mode = 0;
        puts("Using HB FPGA driver");
    }
    return 0;
}

void hgfClose(gf_dev_t dev)
{
    hgfDone();
    gf_dev_detach(dev);
}

HGFPlatform *hgfCreate(void *ctx)
{
    HGFPlatform *p = hgAlloc(ctx, sizeof(HGFPlatform), 0, 0, 0);

    if (p == 0)
        return 0;
    p->ctx = ctx;
    if (hgfOpen(0, &p->dev, &p->mode) != 0) {
        hgFree(ctx, p);
        return 0;
    }
    p->error = 0;
    return p;
}
