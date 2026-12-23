typedef struct VGIRaster VGIRaster;

typedef struct VGIClipJob {
    VGIRaster *raster;
    int quality;
    int fillRule;
    void *callback;
    void *user;
    void *paint;
} VGIClipJob;

typedef struct VGIPoint {
    int x, y;
} VGIPoint;

typedef struct VGISegment {
    short x0, y0, x1, y1;
} VGISegment;

typedef struct VGISegList {
    struct VGISegList *next;
    int count;
    VGISegment *segments;
} VGISegList;

extern int vgiRasterBegin(VGIRaster *r, int quality, int rule, void *callback, void *user, void *paint);
extern int vgiTargetCheckStep(VGIRaster *r, int x0, int y0, int x1, int y1);
extern int vgiRasterEnd(VGIRaster *r, int discard) __asm__("FUN_00040618");

int vgiSegListDraw(VGIClipJob *job, VGISegList *list, VGIPoint p)
{
    int quality;
    int rule;
    int err;
    VGISegList *n;

    if (list->count == 0)
        return 1;
    switch (job->quality) {
    case 0x1200:
        quality = 0;
        break;
    case 0x1201:
        quality = 1;
        break;
    case 0x1202:
        quality = 2;
        break;
    default:
        return 0;
    }
    switch (job->fillRule) {
    case 0x1900:
        rule = 1;
        break;
    case 0x1901:
        rule = 255;
        break;
    default:
        return 0;
    }
    err = vgiRasterBegin(job->raster, quality, rule, job->callback, job->user, job->paint);
    if (err != 0)
        return 0;
    for (n = list; n != 0 && err == 0; n = n->next) {
        int i;

        for (i = n->count - 1; i >= 0 && err == 0; i--) {
            VGISegment *s = &n->segments[i];

            err = vgiTargetCheckStep(job->raster, (s->x0 << 4) + p.x, (s->y0 << 4) + p.y,
                (s->x1 << 4) + p.x, (s->y1 << 4) + p.y);
        }
    }
    if (err == 0 && vgiRasterEnd(job->raster, 0) == 0)
        return 1;
    vgiRasterEnd(job->raster, 1);
    return 0;
}
