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

int nvma_rm_map(nvma_rm_dev *d, int a, int b, int size, int flag, int *seq) __asm__("FUN_0814f880");
int nvma_rm_map(nvma_rm_dev *d, int a, int b, int size, int flag, int *seq)
{
    int m[9];
    *seq = nvma_next_seq(d);
    m[8] = 0;
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = *seq;
    m[3] = 2;
    m[4] = flag != 0;
    m[5] = a;
    m[6] = b;
    m[7] = size - 1;
    if (nvma_send(15, m, sizeof(m))) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}

int nvma_rm_unmap(nvma_rm_dev *d, int h) __asm__("FUN_0814f900");
int nvma_rm_unmap(nvma_rm_dev *d, int h)
{
    int m[3];
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = h;
    if (nvma_rm_free(3, m)) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}

int nvma_rm_bind(nvma_rm_dev *d, int a, int b, int *seq) __asm__("FUN_0814f940");
int nvma_rm_bind(nvma_rm_dev *d, int a, int b, int *seq)
{
    int m[6];
    *seq = nvma_next_seq(d);
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = *seq;
    m[3] = a;
    m[4] = b;
    m[5] = 0;
    if (nvma_send(17, m, sizeof(m))) {
        nvma_error = 3;
        return 0;
    }
    return 1;
}

unsigned long long nvma_rm_time(nvma_rm_dev *d) __asm__("FUN_0814f9c0");
unsigned long long nvma_rm_time(nvma_rm_dev *d)
{
    unsigned long long t;
    if (nvma_rm_get(d->client, d->handle, 11, &t)) {
        nvma_error = 3;
        return 0;
    }
    return t;
}

int nvma_return_false(void) __asm__("FUN_0814fa20");
int nvma_return_false(void)
{
    return 0;
}

void nvma_yield(void *dev) __asm__("FUN_0814fa40");
void nvma_yield(void *dev)
{
    sched_yield();
}
