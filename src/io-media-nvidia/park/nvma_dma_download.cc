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
    int x0;
    int x4;
    char *base;
};

struct nvma_dev {
    char pad0[88];
    nv_fifo *fifo;
    char pad5c[104 - 92];
    unsigned int dl_ctx;
    unsigned int dl_offset;
    char pad70[0xe4 - 112];
    unsigned long long dl_fence[2];
    char padf4[0x2bc - 0xf4];
    nvma_staging dl;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");
void nv_fifo_wait_fence(nv_fifo *f, unsigned long long fence) __asm__("FUN_0814b0c0");

void nvma_dma_download(nvma_dev *dev, unsigned char id, unsigned int src, int spitch, unsigned short w, unsigned short h, char *dst, int dpitch) __asm__("FUN_0814ada0");
void nvma_dma_download(nvma_dev *dev, unsigned char id, unsigned int src, int spitch, unsigned short w, unsigned short h, char *dst, int dpitch)
{
    nv_fifo *f = dev->fifo;
    int cnt[2];
    unsigned char mask = 0;
    int lines = 0x8000 / w;
    if (lines > 0x7ff)
        lines = 0x7ff;
    NV_START(f, 2, 0x184, 2);
    if (id == 1)
        NV_OUT(f, id);
    else
        NV_OUT(f, 2);
    NV_OUT(f, dev->dl_ctx);
    __asm__ volatile ("" : : "r" (dev));
    do {
        for (int i = 0; i < 2; i++) {
            if (mask >> i & 1) {
                nv_fifo_wait_fence(f, dev->dl_fence[i]);
                const char *p = dev->dl.base + (i << 15);
                while (cnt[i]--) {
                    memcpy(dst, p, w);
                    p += w;
                    dst += dpitch;
                }
                mask ^= 1 << i;
                __asm__ volatile ("" : : "r" (mask));
            }
            if (h) {
                unsigned long long fence = nv_fifo_fence(f);
                register int n __asm__("r9") = h;
                __asm__ volatile ("" : : "r" (f));
                if (n > lines)
                    n = lines;
                NV_START(f, 2, 0x30c, 8);
                NV_OUT(f, src);
                NV_OUT(f, dev->dl_offset + (i << 15));
                NV_OUT(f, spitch);
                NV_OUT(f, w);
                NV_OUT(f, w);
                NV_OUT(f, n);
                NV_OUT(f, 0x101);
                NV_OUT(f, 0);
                __asm__ volatile ("" : : "r" (f));
                NV_START(f, 2, 0x50, 1);
                NV_OUT(f, fence);
                nv_fifo_kick(f);
                src += spitch * n;
                dev->dl_fence[i] = fence;
                h -= n;
                cnt[i] = n;
                mask |= 1 << i;
            }
        }
    } while (mask);
}
