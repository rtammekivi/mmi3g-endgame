/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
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

struct nvma_ring_ops {
    void (*wait)(int handle);
};
extern nvma_ring_ops nvma_ring_ops_obj __asm__("d_082c5438");

void nvma_ring_wait_fence(nvma_ring *r, unsigned long long target) __asm__("FUN_0815ea00");
void nvma_ring_wait_fence(nvma_ring *r, unsigned long long target)
{
    if (__builtin_expect(r->fence >= target, 1))
        return;
    while ((r->fence = r->dev->hw.fence + r->fence_base) < target)
        nvma_ring_ops_obj.wait(r->handle);
}
