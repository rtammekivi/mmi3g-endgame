/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: memcpy=0x0804524c */
extern "C" void *memcpy(void *d, const void *s, unsigned int n);

#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nvma_dev;
struct nvma_surf;

struct nv_fifo {
    void *pad0[2];
    nvma_dev *dev;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
    char pad20[48 - 32];
    unsigned long long base;
};

struct nvma_vip_buf {
    unsigned char used;
    char pad1[3];
    unsigned int offset;
    char pad8[4];
    unsigned long long fence;
};

struct nvma_vip_ent {
    char pad0[14];
    unsigned short state;
};

struct nvma_sync_ops {
    void *pad0[2];
    void (*set_dst)(nv_fifo *f, void *s, int v);
    int (*release)(nv_fifo *f, void *s);
};

struct nvma_dev {
    char pad0[72];
    unsigned int mask;
    char pad4c[172 - 76];
    void (*blit)(nv_fifo *f, nvma_vip_buf *b, unsigned short pitch, nvma_surf *s, unsigned short w,
                 unsigned short h, int one);
    char padb0[0x2d8 - 176];
    char *base;
    char pad2dc[0x2fc - 0x2dc];
    nvma_sync_ops sync;
};

struct nvma_surf {
    char pad0[20];
    int state;
    char pad18[28 - 24];
    nvma_dev *dev;
    char pad20[36 - 32];
    unsigned short w;
    unsigned short h;
    char pad28[88 - 40];
    char sync[4];
};

struct nvma_vip {
    char pad0[32];
    nvma_dev *dev;
    unsigned short w;
    unsigned short h;
    char pad28[57 - 40];
    unsigned char rd;
    unsigned char wr;
    char pad3b[68 - 59];
    nv_fifo *fifo;
    unsigned short pitch;
    unsigned char nbuf;
    nvma_vip_buf *bufs;
    nvma_vip_ent *status;
    nvma_vip_ent *ents;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");

void nvma_vip_retire(nvma_vip *v) __asm__("FUN_08156a00");
void nvma_vip_blit(nvma_vip *v, nvma_surf *s, void *dst, unsigned int len) __asm__("FUN_08156ac0");

void nvma_vip_retire(nvma_vip *v)
{
    nv_fifo *f = v->fifo;
    while (v->rd != v->wr) {
        int i = v->rd * 2 + 1;
        if (v->ents[i].state)
            break;
        if (v->bufs[v->rd].fence > (unsigned int)f->dev->mask + f->base)
            break;
        v->ents[i].state = 0x8000;
        v->ents[i - 1].state = 0x8000;
        v->rd = (v->rd + 1) % v->nbuf;
    }
}

void nvma_vip_blit(nvma_vip *v, nvma_surf *s, void *dst, unsigned int len)
{
    nvma_dev *dev = v->dev;
    nv_fifo *f = v->fifo;
    unsigned short w = v->w;
    if (s->w < w)
        w = s->w;
    unsigned short h = v->h;
    if (s->h < h)
        h = s->h;
    nvma_sync_ops *sync = &dev->sync;
    int r = sync->release(f, s->sync);
    dev->blit(f, &v->bufs[v->wr], v->pitch, s, w, h, 1);
    sync->set_dst(f, s->sync, r);
    unsigned long long fence = nv_fifo_fence(f);
    NV_START(f, 2, 0x50, 1);
    NV_OUT(f, fence);
    nv_fifo_kick(f);
    v->bufs[v->wr].fence = fence;
    s->state = 5;
    if (dst)
        memcpy(dst, dev->base + v->bufs[v->wr].offset, len);
}
