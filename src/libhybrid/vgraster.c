#include <string.h>

extern int vgiFenceKick(void *r) __asm__("FUN_0003f8f0");

typedef struct VGIRaster {
    int unk00;
    void *(*realloc)(void *, unsigned);
    int unk08;
    int unk0c;
    void *slots[64];
    char pad110[0x118 - 0x110];
    char *rows;
    float scale;
    int rowBytes;
    char pad124[0x12c - 0x124];
    int width;
    int height;
    int unk134;
    int unk138;
    int unk13c;
    int pad140[2];
    int cw;
    int ch;
    int pad150[2];
    int cw2;
    int ch2;
} VGIRaster;

int vgiFenceWait(VGIRaster *r)
{
    if (r == 0 || r->unk13c != 0)
        return 3;
    return vgiFenceKick(r);
}

static __inline__ int vgiMin(int a, int b)
{
    if (b < a)
        a = b;
    return a;
}

static __inline__ int vgiClamp(int v)
{
    return vgiMin(v & ~(v >> 31), 0x800);
}

VGIRaster *vgiRasterCreate(int w, int h, void *(*realloc)(void *, unsigned))
{
    int a;
    int b;
    int total;
    VGIRaster *r;

    w = vgiClamp(w);
    h = vgiClamp(h);
    if (realloc == 0)
        return 0;
    a = h * 4 + 0x494;
    b = w << 6;
    total = a + (w << 8);
    r = realloc(0, total);
    if (r == 0)
        return 0;
    memset(r, 0, total);
    r->realloc = realloc;
    r->rows = (char *)r + a;
    r->rowBytes = b;
    r->width = w;
    r->height = h;
    r->cw = w;
    r->ch = h;
    r->unk138 = 1;
    r->cw2 = w;
    r->ch2 = h;
    r->unk13c = 0;
    r->scale = 16384.0f;
    return r;
}

int vgiRasterDestroy(VGIRaster *r)
{
    void *(*f)(void *, unsigned);
    int i;

    if (r == 0)
        return 2;
    f = r->realloc;
    for (i = 0; i < 64; i++) {
        if (r->slots[i] != 0)
            f(r->slots[i], 0);
    }
    if (r->unk00 != 0)
        f((void *)r->unk00, 0);
    f(r, 0);
    return 0;
}
