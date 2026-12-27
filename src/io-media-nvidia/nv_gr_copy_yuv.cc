/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nv_fifo {
    void *dev;
    int chid;
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
void nv_image_setup(nv_fifo *f, int i, unsigned offset, unsigned pitch, unsigned w, unsigned short h, unsigned fmt,
                    unsigned point) __asm__("FUN_08153320");

void nv_gr_copy_yuv(nv_fifo *f, unsigned src, unsigned short src_pitch, unsigned luma, unsigned chroma,
                    unsigned short pitch, unsigned short w, unsigned short h) __asm__("FUN_08155400");
void nv_gr_copy_yuv(nv_fifo *f, unsigned src, unsigned short src_pitch, unsigned luma, unsigned chroma,
                    unsigned short pitch, unsigned short w, unsigned short h)
{
    unsigned uv;
    nv_image_setup(f, 0, src, src_pitch, w, h, 0xd01, 0x11000000);
    NV_START(f, 1, 0x270, 1);
    NV_OUT(f, 0xff0000);
    NV_START(f, 1, 0x260, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x278, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x268, 1);
    NV_OUT(f, 0x01080000);
    NV_START(f, 1, 0x280, 1);
    NV_OUT(f, 0x20c0);
    NV_START(f, 1, 0x284, 1);
    NV_OUT(f, 0x10000000);
    NV_START(f, 1, 0x288, 2);
    NV_OUT(f, 12);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x200, 5);
    NV_OUT(f, w << 16);
    NV_OUT(f, h << 16);
    NV_OUT(f, 0x109);
    NV_OUT(f, pitch | (pitch << 16));
    NV_OUT(f, luma);
    {
        unsigned xy;
        NV_START(f, 1, 0xdfc, 1);
        NV_OUT(f, 8);
        uv = 0;
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, 0);
        NV_OUT(f, 0);
        uv = w;
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, xy = w);
        NV_OUT(f, 0);
        uv = w | (h << 16);
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, xy = w | (h << 16));
        NV_OUT(f, 0);
        uv = h << 16;
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, xy = h << 16);
        NV_OUT(f, 0);
        NV_START(f, 1, 0xdfc, 1);
        NV_OUT(f, 0);
    }
    nv_fifo_kick(f);
    NV_START(f, 1, 0x248, 1);
    NV_OUT(f, 0x22000000);
    NV_START(f, 1, 0x270, 1);
    NV_OUT(f, 0xff00);
    NV_START(f, 1, 0x274, 1);
    NV_OUT(f, 0xff);
    NV_START(f, 1, 0x260, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x278, 1);
    NV_OUT(f, 0);
    NV_START(f, 1, 0x268, 1);
    NV_OUT(f, 0x01080208);
    NV_START(f, 1, 0x280, 1);
    NV_OUT(f, 0x30cd);
    NV_START(f, 1, 0x284, 1);
    NV_OUT(f, 0x10000000);
    NV_START(f, 1, 0x288, 1);
    NV_OUT(f, 0x010d0c00);
    {
        unsigned short x = w >> 1, y = h >> 1;
        NV_START(f, 1, 0x200, 5);
        NV_OUT(f, x << 16);
        NV_OUT(f, y << 16);
        NV_OUT(f, 0x10a);
        NV_OUT(f, pitch | (pitch << 16));
        NV_OUT(f, chroma);
    }
    {
        unsigned xy;
        NV_START(f, 1, 0xdfc, 1);
        NV_OUT(f, 8);
        uv = 0;
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, 0);
        NV_OUT(f, 0);
        uv = w;
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, xy = w >> 1);
        NV_OUT(f, 0);
        uv = w | (h << 16);
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        xy = (h >> 1) << 16;
        xy |= w >> 1;
        NV_OUT(f, xy);
        NV_OUT(f, 0);
        uv = h << 16;
        NV_START(f, 1, 0xc98, 1);
        NV_OUT(f, uv);
        NV_START(f, 1, 0xc28, 2);
        NV_OUT(f, xy = (h >> 1) << 16);
        NV_OUT(f, 0);
        NV_START(f, 1, 0xdfc, 1);
        NV_OUT(f, 0);
    }
    nv_fifo_kick(f);
}
