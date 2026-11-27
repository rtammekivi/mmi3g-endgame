/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *, const void *, unsigned);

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
void pb_kick(Pb *pb) __asm__("FUN_081519a0");

struct NvGr {
    char pad[88];
    Pb *pb;
};

struct GrSurf {
    char pad[20];
    NvGr *gr;
    int x18;
    unsigned pitch;
    unsigned handle;
    int x24;
    unsigned offset;
};

void nv_gr_upload(GrSurf *s, int unused, unsigned short x, unsigned short y, unsigned short w, unsigned short h,
                  const char *src, int stride) __asm__("FUN_08154a80");
void nv_gr_upload(GrSurf *s, int unused, unsigned short x, unsigned short y, unsigned short w, unsigned short h,
                  const char *src, int stride)
{
    Pb *pb = s->gr->pb;
    unsigned words = (w + 3) >> 2;
    if (pb->free <= 4)
        pb_make_room(pb, 4);
    pb->buf[pb->put++] = 0x100300;
    pb->free -= 5;
    pb->buf[pb->put++] = 10;
    pb->buf[pb->put++] = s->pitch | (s->pitch << 16);
    pb->buf[pb->put++] = s->offset;
    pb->buf[pb->put++] = s->offset;
    if (pb->free <= 4)
        pb_make_room(pb, 4);
    pb->buf[pb->put++] = 0x10e3f0;
    pb->free -= 5;
    pb->buf[pb->put++] = s->handle;
    pb->buf[pb->put++] = x | (y << 16);
    pb->buf[pb->put++] = w | (h << 16);
    pb->buf[pb->put++] = (words << 2) | (h << 16);
    while (h-- != 0) {
        if (pb->free <= (int)words)
            pb_make_room(pb, words);
        pb->buf[pb->put++] = (words << 18) | 0xe400;
        pb->free -= words + 1;
        memcpy(&pb->buf[pb->put], src, w);
        pb->put += words;
        src += stride;
    }
    pb_kick(pb);
}
