/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fno-gcse */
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

void nvma_ring_term(nvma_ring *r) __asm__("FUN_081608c0");

void nvma_ring_reserve(nvma_ring *r, unsigned int n) __asm__("FUN_0815e880");
void nvma_ring_reserve(nvma_ring *r, unsigned int n)
{
    volatile unsigned int scratch;
    int waited = 0;
    int put = r->put;
    __asm__ volatile ("" : : "r" (n));
    for (;;) {
        int max = r->max;
        if (r->cur >= max) {
            unsigned int left = r->end - put;
            __asm__ volatile ("" : : "r" (left));
            if (left > n)
                return;
            for (;;) {
                if (max)
                    break;
                max = r->dev->hw.get >> 2;
                r->max = max;
            }
            if (left == n)
                return;
            for (;;) {
                if (put >= r->end)
                    break;
                r->buf[put] = 0x10000000;
                r->put = ++put;
            }
            r->put = 0;
            r->cur = 0;
            if (r->flush)
                scratch = r->buf[0];
            r->dev->hw.put = 0;
            max = r->max;
            __asm__ volatile ("" : : "r" (put));
            put = r->put;
        }
        unsigned int avail = max - put;
        if (avail > n)
            return;
        if (avail == n) {
            if (put + n == max) {
                do
                    r->max = r->dev->hw.get >> 2;
                while (r->max == max);
            }
            return;
        }
        if (waited) {
            nvma_ring_ops_obj.wait(r->handle);
            put = r->put;
        }
        r->max = r->dev->hw.get >> 2;
        waited = 1;
    }
}

void nvma_ring_wait_fence(nvma_ring *r, unsigned long long target) __asm__("FUN_0815ea00");
void nvma_ring_wait_fence(nvma_ring *r, unsigned long long target)
{
    if (__builtin_expect(r->fence >= target, 1))
        return;
    for (;;) {
        r->fence = r->fence_base + r->dev->hw.fence;
        if (r->fence >= target)
            return;
        nvma_ring_ops_obj.wait(r->handle);
    }
}
