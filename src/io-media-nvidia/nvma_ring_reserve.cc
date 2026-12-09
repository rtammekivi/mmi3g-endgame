/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-gcse */
struct nvma_hw {
    char pad0[44];
    volatile unsigned int put;
    char pad30[52 - 48];
    volatile unsigned int get;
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
};

struct nvma_ring_ops {
    void (*wait)(int handle);
};
extern nvma_ring_ops nvma_ring_ops_obj __asm__("d_082c5438");

void nvma_ring_reserve(nvma_ring *r, unsigned int n) __asm__("FUN_0815e880");
void nvma_ring_reserve(nvma_ring *r, unsigned int n)
{
    volatile unsigned int scratch;
    int waited = 0;
    int put = r->put;
    unsigned int left;
    for (;;) {
        int cur = r->cur;
        int max = r->max;
        if (cur >= max) {
            int end = r->end;
            left = end - put;
            if (left > n)
                return;
        wait_max:
            if (!max) {
                max = r->max = r->dev->hw.get >> 2;
                goto wait_max;
            }
            if (left == n)
                return;
        pad:
            if (put < end) {
                r->buf[put] = 0x10000000;
                int next = put + 1;
                r->put = next;
                put = next;
                end = r->end;
                goto pad;
            }
            r->put = 0;
            r->cur = 0;
            if (r->flush)
                scratch = r->buf[0];
            r->dev->hw.put = 0;
            max = r->max;
            put = r->put;
        }
        left = max - put;
        if (left > n)
            return;
        if (left == n) {
            if (max == put + n) {
                unsigned int m;
                do {
                    m = r->dev->hw.get >> 2;
                    r->max = m;
                } while (m == max);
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
