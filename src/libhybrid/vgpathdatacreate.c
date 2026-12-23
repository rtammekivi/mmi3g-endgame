#include <string.h>

#define VGI_QUEUE_TAG 0xdefa110cu

typedef struct VGIPathData {
    void *list;
    void *buf;
    void *array;
    char rows[4][0x100];
    char wide[0x200];
    int block[8];
} VGIPathData;

extern const unsigned char vgiPathDataSegments[] __asm__("d_00049acc") __attribute__((visibility("hidden")));
extern const float vgiPathDataCoords[] __asm__("d_00049ad0") __attribute__((visibility("hidden")));

extern void *vgiAllocTagged(unsigned tag, int size) __asm__("FUN_00024d8c");
extern void vgiClearBlock(VGIPathData *d);
extern void *vgiChainListCreate(void);
extern void *vgiScratchCreate(void);
extern void *vgiPathCreate(int format, int datatype, float scale, float bias, int segments, int coords, int caps)
    __asm__("FUN_00031328");
extern int vgiPathAppend(void *path, const unsigned char *segs, int n, const float *coords) __asm__("FUN_0003430c");
extern void vgiPathDataDestroy(void *p);

VGIPathData *vgiPathDataCreate(void)
{
    VGIPathData *d = vgiAllocTagged(VGI_QUEUE_TAG, sizeof *d);

    if (d == 0)
        return 0;
    d->list = 0;
    d->buf = 0;
    d->array = 0;
    memset(d->rows[0], 0, sizeof d->rows[0]);
    memset(d->rows[1], 0, sizeof d->rows[1]);
    memset(d->rows[2], 0, sizeof d->rows[2]);
    memset(d->rows[3], 0, sizeof d->rows[3]);
    memset(d->wide, 0, sizeof d->wide);
    vgiClearBlock(d);
    d->list = vgiChainListCreate();
    d->buf = vgiScratchCreate();
    if (d->list == 0 || d->buf == 0) {
        vgiPathDataDestroy(d);
        return 0;
    }
    d->array = vgiPathCreate(0, 3, 1.0f, 0.0f, 4, 8, 0);
    if (d->array != 0) {
        if (vgiPathAppend(d->array, vgiPathDataSegments, 4, vgiPathDataCoords) != 0)
            return d;
    }
    vgiPathDataDestroy(d);
    return 0;
}
