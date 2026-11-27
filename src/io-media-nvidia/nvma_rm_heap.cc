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
    int offset;
    int size;
    int x328;
    int mapped;
};

int nvma_next_seq(nvma_rm_dev *d) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
int nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");
int nvma_rm_get(int client, int handle, int op, void *out) __asm__("FUN_0815b5a0");

int nvma_rm_heap_destroy(nvma_rm_dev *d, int h) __asm__("FUN_0814fbc0");
int nvma_rm_heap_destroy(nvma_rm_dev *d, int h)
{
    int q[3];
    int m[24];
    q[0] = d->client;
    q[1] = d->handle;
    q[2] = h;
    nvma_rm_free(11, q);
    memset(m, 0, sizeof(m));
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = 3;
    m[8] = 0xf00;
    m[10] = 1;
    m[13] = h + 1;
    nvma_rm_free(12, m);
    return 1;
}

int nvma_rm_query(nvma_rm_dev *d, int a, int *p, int *q) __asm__("FUN_0814fc40");
int nvma_rm_query(nvma_rm_dev *d, int a, int *p, int *q)
{
    int m[8] = { 0 };
    *p = 0;
    *q = 0;
    m[0] = a;
    if (nvma_rm_get(d->client, d->handle, 14, m))
        return 0;
    *p = m[2];
    *q = m[5];
    return 1;
}
