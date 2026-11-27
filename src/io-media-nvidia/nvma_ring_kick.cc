/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
/* asmtree-syms: free=0x08045e64 */
extern "C" void free(void *p);

struct nvma_hw {
    char pad0[44];
    volatile unsigned int put;
    char pad30[52 - 48];
    volatile unsigned int get;
    char pad38[68 - 56];
    volatile unsigned int fence;
};

struct nvma_dev {
    char pad0[0x2fc];
    nvma_hw hw;
};

struct nvma_ring {
    int handle;
    nvma_dev *dev;
    int cur;
    int max;
    int end;
    int put;
    unsigned int *buf;
    unsigned char flush;
    char pad1d[32 - 29];
    int mem;
    char pad24[44 - 36];
    unsigned long long fence;
    unsigned long long fence_base;
};

struct nvma_obj {
    char pad0[0x2c8];
    nvma_ring *ring;
};

struct nvma_ring_ops {
    void (*wait)(int handle);
    void *pad4[7];
    int (*release)(nvma_obj *o, int mem, nvma_dev *dev, unsigned int *buf);
};
extern nvma_ring_ops nvma_ring_ops_obj __asm__("d_082c5438");

void nvma_ring_kick(nvma_ring *r) __asm__("FUN_0815e980");
void nvma_ring_kick(nvma_ring *r)
{
    volatile unsigned int scratch;
    if (r->cur + 16 > r->put)
        return;
    if (r->put == r->end)
        r->cur = r->put = 0;
    else
        r->cur = r->put & ~15;
    if (r->flush)
        scratch = r->buf[r->cur];
    r->dev->hw.put = r->cur << 2;
}
