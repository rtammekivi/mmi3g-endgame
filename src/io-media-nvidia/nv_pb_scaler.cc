/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct Pb {
    int handle;
    int x4;
    void *dev;
    int xc;
    int x10;
    int put;
    int free;
    unsigned *buf;
};

void pb_make_room(Pb *pb, int n) __asm__("FUN_081518e0");

void pb_scaler_set(Pb *pb, unsigned offset, unsigned size, unsigned short x, unsigned short y, unsigned fmt)
    __asm__("FUN_081537a0");
void pb_scaler_set(Pb *pb, unsigned offset, unsigned size, unsigned short x, unsigned short y, unsigned fmt)
{
    if (pb->free <= 5)
        pb_make_room(pb, 5);
    pb->buf[pb->put++] = 0x142200;
    pb->free -= 6;
    pb->buf[pb->put++] = x << 16;
    pb->buf[pb->put++] = y << 16;
    pb->buf[pb->put++] = fmt | 0x100;
    pb->buf[pb->put++] = size | (size << 16);
    pb->buf[pb->put++] = offset;
}

struct NvGr {
    char pad[88];
    Pb *pb;
};

struct ScalerSurf {
    char pad[32];
    unsigned offset;
};

struct Scaler {
    char pad[32];
    NvGr *gr;
    unsigned short x;
    unsigned short y;
    unsigned size;
    char pad2c[124 - 44];
    ScalerSurf surf;
};

void scaler_load(Scaler *s) __asm__("FUN_08153860");
void scaler_load(Scaler *s)
{
    ScalerSurf *surf = &s->surf;
    Pb *pb = s->gr->pb;
    unsigned size = s->size;
    unsigned offset = surf->offset;
    unsigned short x = s->x;
    unsigned short y = s->y;
    if (pb->free <= 5)
        pb_make_room(pb, 5);
    pb->buf[pb->put++] = 0x142200;
    pb->free -= 6;
    pb->buf[pb->put++] = x << 16;
    pb->buf[pb->put++] = y << 16;
    pb->buf[pb->put++] = 0x108;
    pb->buf[pb->put++] = size | (size << 16);
    pb->buf[pb->put++] = offset;
}
