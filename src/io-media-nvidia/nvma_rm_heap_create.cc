/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 sched_yield=0x08045dbc */
extern "C" void *memset(void *d, int c, unsigned int n);
extern "C" int sched_yield(void);
extern int nvma_error __asm__("d_0838215c");

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d8 - 44];
    int base;
};

struct nvma_heap_obj {
    char pad0[0x320];
    volatile int offset;
    volatile int size;
    volatile int x328;
    volatile int mapped;
};

int nvma_next_seq(nvma_rm_dev *d) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
int nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");
int nvma_rm_get(int client, int handle, int op, void *out) __asm__("FUN_0815b5a0");

int nvma_rm_heap_create(nvma_rm_dev *d, int size, int *h, nvma_heap_obj **out, unsigned char *kind, int *addr) __asm__("FUN_0814fa60");
int nvma_rm_heap_create(nvma_rm_dev *d, int size, int *h, nvma_heap_obj **out, unsigned char *kind, int *addr)
{
    int q[8];
    int m[24];
    *h = nvma_next_seq(d);
    int t = nvma_next_seq(d);
    memset(m, 0, sizeof(m));
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = 2;
    m[6] = 0xf00;
    m[7] = t;
    m[8] = 2;
    m[9] = 0xc000;
    m[11] = size;
    if (nvma_send(13, m, sizeof(m))) {
        nvma_error = 2;
        return 0;
    }
    int off = m[14];
    *kind = 1;
    *addr = d->base + off;
    q[0] = d->client;
    q[1] = d->handle;
    q[2] = *h;
    q[3] = 0x1774;
    q[4] = 1;
    q[5] = m == 0;
    if (nvma_send(12, q, sizeof(q))) {
        nvma_error = 3;
        memset(m, 0, sizeof(m));
        m[0] = d->client;
        m[1] = d->handle;
        m[2] = 3;
        m[8] = 0xf00;
        m[10] = 1;
        m[13] = t;
        nvma_rm_free(12, m);
        return 0;
    }
    nvma_heap_obj *o = (nvma_heap_obj *)q[6];
    o->mapped = 0;
    o->size = size;
    o->offset = off;
    o->x328 = 0;
    o->mapped = 1;
    *out = o;
    return 1;
}
