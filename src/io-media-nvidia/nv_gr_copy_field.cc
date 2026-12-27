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

struct VidSurf {
    char pad[40];
    unsigned offset;
    int pitch;
    char pad30[116 - 48];
    unsigned handle;
};

struct VidSrc {
    int x0;
    unsigned offset;
};

#define NV_METHOD(pb, m, v)                                                                                            \
    do {                                                                                                               \
        if (pb->free <= 1)                                                                                             \
            pb_make_room(pb, 1);                                                                                       \
        pb->buf[pb->put++] = m;                                                                                        \
        pb->free -= 2;                                                                                                 \
        pb->buf[pb->put++] = v;                                                                                        \
    } while (0)

void pb_make_room(Pb *pb, int n) __asm__("FUN_081518e0");
void nv_gr_copy_rect(Pb *pb, unsigned src, unsigned short w, unsigned dst_handle, unsigned dst, unsigned short pitch,
                     unsigned short x, unsigned short h) __asm__("FUN_08155400");
void nv_gr_copy_field(Pb *pb, VidSrc *src, unsigned short w, VidSurf *s, unsigned short x, unsigned short h,
                      unsigned char interlaced) __asm__("FUN_08154c80");

void nv_gr_copy_field(Pb *pb, VidSrc *src, unsigned short w, VidSurf *s, unsigned short x, unsigned short h,
                      unsigned char interlaced)
{
    NV_METHOD(pb, 0x42304, 0);
    NV_METHOD(pb, 0x4222c, 0);
    if (interlaced) {
        nv_gr_copy_rect(pb, src->offset, w * 2, s->handle, s->offset, (unsigned short)s->pitch * 2, x, h / 2);
        nv_gr_copy_rect(pb, src->offset + w, w * 2, s->handle + s->pitch, s->offset + s->pitch,
                        (unsigned short)s->pitch * 2, x, h / 2);
    } else {
        nv_gr_copy_rect(pb, src->offset, w, s->handle, s->offset, s->pitch, x, h);
    }
}
