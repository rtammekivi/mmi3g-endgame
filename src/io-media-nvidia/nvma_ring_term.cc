/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct nvma_hw {
    char pad0[44];
    unsigned int put;
    char pad30[52 - 48];
    unsigned int get;
};

struct nvma_dev {
    char pad0[0x200];
    volatile unsigned int busy;
    char pad204[0x2fc - 0x204];
    nvma_hw hw;
};

struct nvma_ring {
    int handle;
    nvma_dev *dev;
    int cur;
    int max;
    int end;
    int put;
    union {
        unsigned int *buf;
        unsigned int buf_addr;
    };
    unsigned char flush;
    char pad1d[32 - 29];
    int mem;
    unsigned long long fence_cur;
    unsigned long long fence;
};

struct nvma_ops {
    void *pad0[16];
    void (*wait)(int handle);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

int nvma_ring_reserve(nvma_ring *r, unsigned int n) __asm__("FUN_0815e880");
void nvma_ring_kick(nvma_ring *r) __asm__("FUN_0815e980");

void nvma_ring_term(nvma_ring *r) __asm__("FUN_081608c0");
void nvma_ring_term(nvma_ring *r)
{
    nvma_ring_reserve(r, 1);
    int put = r->put;
    r->buf[put] = 0x70000000;
    r->put = ++put;
    if (__builtin_expect((put & 15) != 0, 0)) {
        nvma_ring_reserve(r, 16 - (put & 15));
        if (r->put & 15)
            goto pad;
        goto done;
    }
    goto check;
pad:
    r->buf[r->put++] = 0x10000000;
check:
    if (__builtin_expect((r->put & 15) != 0, 1))
        goto pad;
done:
    nvma_ring_kick(r);
    while (r->dev->hw.get != r->dev->hw.put)
        nvma_ops_obj.wait(r->handle);
    goto test;
body:
    nvma_ops_obj.wait(r->handle);
test:
    if (r->dev->busy)
        goto body;
    r->fence = r->fence_cur;
}
