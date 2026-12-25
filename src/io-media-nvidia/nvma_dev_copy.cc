/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c __sdivsi3_i4=0x08045000 */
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

struct nvma_upload_ring {
    char *base;
    int idx;
    unsigned long long fence[4];
    unsigned long long read_fence[2];
};

struct nvma_staging {
    int x0;
    int x4;
    char *base;
};

struct nvma_dev {
    char pad0[88];
    nv_fifo *fifo;
    char pad5c[96 - 92];
    unsigned int up_ctx;
    unsigned int up_offset;
    unsigned int dl_ctx;
    unsigned int dl_offset;
    char pad70[0xbc - 112];
    nvma_upload_ring up;
    char padf4[0x2bc - 0xf4];
    nvma_staging dl;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");
void nv_fifo_wait_fence(nv_fifo *f, unsigned long long fence) __asm__("FUN_0814b0c0");

void nvma_dev_copy(nvma_dev *dev, unsigned char id, unsigned int dst, int dpitch, unsigned short w, unsigned short h,
                   const char *src, int spitch, unsigned char flag) __asm__("FUN_0814aac0");
void nvma_dev_copy(nvma_dev *dev, unsigned char id, unsigned int dst, int dpitch, unsigned short w, unsigned short h,
                   const char *src, int spitch, unsigned char flag)
{
    nv_fifo *f = dev->fifo;
    unsigned long long fence;
    int lines = 0x80000 / w;
    if (lines > 0x7ff)
        lines = 0x7ff;
    NV_START(f, 2, 0x184, 2);
    NV_OUT(f, dev->up_ctx);
    if (id == 1)
        NV_OUT(f, 1);
    else
        NV_OUT(f, 2);
    while (h) {
        int n = h;
        nvma_upload_ring *up = &dev->up;
        if (n > lines)
            n = lines;
        int idx = up->idx;
        fence = nv_fifo_fence(f);
        char *p = dev->up.base + idx * 0x80000;
        nv_fifo_wait_fence(f, dev->up.fence[idx]);
        int i = n;
        while (i--) {
            memcpy(p, src, w);
            p += w;
            src += spitch;
        }
        NV_START(f, 2, 0x30c, 8);
        NV_OUT(f, idx * 0x80000 + dev->up_offset);
        NV_OUT(f, dst);
        NV_OUT(f, w);
        NV_OUT(f, dpitch);
        NV_OUT(f, w);
        NV_OUT(f, n);
        NV_OUT(f, (flag << 8) | 1);
        NV_OUT(f, 0);
        NV_START(f, 2, 0x50, 1);
        NV_OUT(f, fence);
        nv_fifo_kick(f);
        dst += dpitch * n;
        dev->up.fence[idx] = fence;
        up->idx = (up->idx + 1) & 3;
        h -= n;
    }
}

void nvma_dev_read(nvma_dev *dev, unsigned char id, unsigned int src, int spitch, unsigned short w, unsigned short h,
                   char *dst, int dpitch) __asm__("FUN_0814ada0");
void nvma_dev_read(nvma_dev *dev, unsigned char id, unsigned int src, int spitch, unsigned short w, unsigned short h,
                   char *dst, int dpitch)
{
    nv_fifo *f = dev->fifo;
    int cnt[2];
    int lines;
    unsigned char mask = 0;
    unsigned long long fence;
    lines = 0x8000 / w;
    if (lines > 0x7ff)
        lines = 0x7ff;
    NV_START(f, 2, 0x184, 2);
    if (id == 1)
        NV_OUT(f, 1);
    else
        NV_OUT(f, 2);
    NV_OUT(f, dev->dl_ctx);
    do {
        for (int i = 0; i < 2; i++) {
            if (mask & (1 << i)) {
                nvma_staging *dl = &dev->dl;
                char *p = dl->base + (i << 15);
                nv_fifo_wait_fence(f, dev->up.read_fence[i]);
                while (cnt[i]--) {
                    memcpy(dst, p, w);
                    p += w;
                    dst += dpitch;
                }
                mask ^= 1 << i;
            }
            if (h) {
                fence = nv_fifo_fence(f);
                int off = i * 0x8000;
                int n = h;
                if (n > lines)
                    n = lines;
                NV_START(f, 2, 0x30c, 8);
                NV_OUT(f, src);
                NV_OUT(f, off + dev->dl_offset);
                NV_OUT(f, spitch);
                NV_OUT(f, w);
                NV_OUT(f, w);
                NV_OUT(f, n);
                NV_OUT(f, 0x101);
                NV_OUT(f, 0);
                NV_START(f, 2, 0x50, 1);
                NV_OUT(f, fence);
                nv_fifo_kick(f);
                src += spitch * n;
                dev->up.read_fence[i] = fence;
                h -= n;
                cnt[i] = n;
                mask |= 1 << i;
            }
        }
    } while (mask);
}
