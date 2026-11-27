/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct nv_fifo {
    void *dev;
    int chid;
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
};

struct nvma_staging {
    char *base;
    int idx;
    unsigned long long fence[4];
};

struct nvma_dev {
    char pad0[88];
    nv_fifo *fifo;
    char pad5c[96 - 92];
    unsigned int dma_ctx;
    unsigned int dma_offset;
    char pad68[0xbc - 104];
    nvma_staging st;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");
void nv_fifo_wait_fence(nv_fifo *f, unsigned long long fence) __asm__("FUN_0814b0c0");

void nvma_dma_upload(nvma_dev *dev, unsigned char id, unsigned int dst, int dpitch, unsigned short w, unsigned short h, const char *src, int spitch, unsigned char flag) __asm__("FUN_0814aac0");
void nvma_dma_upload(nvma_dev *dev, unsigned char id, unsigned int dst, int dpitch, unsigned short w, unsigned short h, const char *src, int spitch, unsigned char flag)
{
    nv_fifo *f = dev->fifo;
    int lines = 0x80000 / w;
    if (lines > 0x7ff)
        lines = 0x7ff;
    NV_START(f, 2, 0x184, 2);
    NV_OUT(f, dev->dma_ctx);
    NV_OUT(f, id == 1 ? 1 : 2);
    while (h) {
        int n = h;
        if (n > lines)
            n = lines;
        nvma_staging *st = &dev->st;
        int idx = st->idx;
        unsigned long long fence = nv_fifo_fence(f);
        char *p = st->base + (idx << 19);
        nv_fifo_wait_fence(f, st->fence[idx]);
        for (int i = n; i--;) {
            memcpy(p, src, w);
            p += w;
            src += spitch;
        }
        NV_START(f, 2, 0x30c, 8);
        NV_OUT(f, dev->dma_offset + (idx << 19));
        NV_OUT(f, dst);
        NV_OUT(f, w);
        NV_OUT(f, dpitch);
        NV_OUT(f, w);
        NV_OUT(f, n);
        NV_OUT(f, flag << 8 | 1);
        NV_OUT(f, 0);
        NV_START(f, 2, 0x50, 1);
        NV_OUT(f, fence);
        nv_fifo_kick(f);
        dst += dpitch * n;
        st->fence[idx] = fence;
        st->idx = (st->idx + 1) & 3;
        h -= n;
    }
}
