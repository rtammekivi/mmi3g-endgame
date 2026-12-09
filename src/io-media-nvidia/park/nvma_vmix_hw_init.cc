/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing -fforce-addr */
/* asmtree-syms: free=0x08045e64 calloc=0x08045510 */
extern "C" void free(void *p);
extern "C" void *calloc(unsigned int n, unsigned int size);

extern int nvma_error __asm__("d_0838215c");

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
    char pad3c[72 - 60];
    void *op0;
    void *op1;
    void *op2;
    void *op3;
};

struct nvma_obj {
    char pad0[0x2c8];
    nvma_ring *ring;
};

struct nvma_ring_ops {
    void (*wait)(int handle);
    void *pad4[6];
    int (*alloc)(nvma_obj *o, int size, int *mem, nvma_dev **dev, unsigned char *flush, unsigned int **buf);
    int (*release)(nvma_obj *o, int mem, nvma_dev *dev, unsigned int *buf);
};
extern nvma_ring_ops nvma_ring_ops_obj __asm__("d_082c5438");


void nvma_ring_reserve(nvma_ring *r, unsigned int n) __asm__("FUN_0815e880");
void nvma_ring_kick(nvma_ring *r) __asm__("FUN_0815e980");
void nvma_ring_wait_fence(nvma_ring *r, unsigned long long target) __asm__("FUN_0815ea00");
void nvma_ring_free(nvma_obj *o) __asm__("FUN_0815ea80");
void nvma_ring_op1(void) __asm__("FUN_081600c0");
void nvma_ring_op3(void) __asm__("FUN_081608a0");

int nvma_vmix_hw_init(nvma_obj *o) __asm__("FUN_0815e600");
int nvma_vmix_hw_init(nvma_obj *o)
{
    nvma_ring *r = (nvma_ring *)calloc(1, sizeof(nvma_ring));
    if (!r) {
        nvma_error = 1;
        return 0;
    }
    unsigned char flush;
    r->handle = (int)o;
    o->ring = r;
    if (!nvma_ring_ops_obj.alloc(o, 0x100000, &r->mem, &r->dev, &flush, &r->buf)) {
        free(r);
        o->ring = 0;
        return 0;
    }
    r->flush = flush == 1;
    r->end = 0x40000;
    r->cur = 0;
    r->max = 0;
    __typeof__(r->put) *pbv0_ = &(r->put); *pbv0_ = 0;
    nvma_ring_reserve(r, 4);
    register __typeof__(0x32000001) k_0x32000001 __asm__("r14") = 0x32000001;
    register __typeof__(0x71000000) k_0x71000000 __asm__("r4") = 0x71000000;
    register __typeof__(0x10000000) k_0x10000000 __asm__("r1") = 0x10000000;
    int p = r->put;
    r->buf[p++] = k_0x32000001;
    r->buf[p++] = k_0x71000000;
    r->buf[p++] = 0;
    __typeof__(r->buf[p++]) *pbv1_ = &(r->buf[p++]); *pbv1_ = 0x70000000;
    r->put = p;
    if (r->put & 15)
        nvma_ring_reserve(r, 16 - (r->put & 15));
    while (r->put & 15)
        r->buf[r->put++] = k_0x10000000;
    nvma_ring_kick(r);
    { register __typeof__(r) r_h __asm__("r1") = r;
    r_h->op0 = (void *)nvma_ring_free;
    }
    r->op1 = (void *)nvma_ring_op1;
    r->op2 = (void *)nvma_ring_wait_fence;
    { register __typeof__(r) r_h __asm__("r1") = r;
    r_h->op3 = (void *)nvma_ring_op3;
    }
    return 1;
}
