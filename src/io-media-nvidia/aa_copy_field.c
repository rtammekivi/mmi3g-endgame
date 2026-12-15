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

extern int aa_vfshift;
extern struct VidSrc *aa_vprev_src;
extern unsigned aa_vprev_off;

void pb_make_room(struct Pb *pb, int n) __asm__("FUN_081518e0");
void nv_gr_copy_rect(struct Pb *pb, unsigned src, unsigned short w, unsigned dst_handle, unsigned dst,
                     unsigned short pitch, unsigned short x, unsigned short h) __asm__("FUN_08155400");
void nv_gr_copy_field(struct Pb *pb, struct VidSrc *src, unsigned short w, struct VidSurf *s, unsigned short x,
                      unsigned short h, unsigned char interlaced) __asm__("FUN_08154c80");

void nv_gr_copy_field(struct Pb *pb, struct VidSrc *src, unsigned short w, struct VidSurf *s, unsigned short x,
                      unsigned short h, unsigned char interlaced)
{
    if (pb->free <= 1)
        pb_make_room(pb, 1);
    pb->buf[pb->put++] = 0x42304;
    pb->free -= 2;
    pb->buf[pb->put++] = 0;
    if (pb->free <= 1)
        pb_make_room(pb, 1);
    pb->buf[pb->put++] = 0x4222c;
    pb->free -= 2;
    pb->buf[pb->put++] = 0;
    if (interlaced) {
        int k = aa_vfshift;
        unsigned top = src->offset;
        unsigned bottom = (src == aa_vprev_src ? aa_vprev_off : src->offset) + w;
        if (k > 0)
            bottom += k * 2 * w;
        else
            top -= k * 2 * w;
        nv_gr_copy_rect(pb, top, w * 2, s->handle, s->offset, s->pitch * 2, x, h / 2);
        nv_gr_copy_rect(pb, bottom, w * 2, s->handle + s->pitch, s->offset + s->pitch, s->pitch * 2, x, h / 2);
    } else {
        nv_gr_copy_rect(pb, src->offset, w, s->handle, s->offset, s->pitch, x, h);
    }
}
