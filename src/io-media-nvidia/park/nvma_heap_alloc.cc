/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-if-conversion */
/* asmtree-syms: memset=0x08045954 */
extern "C" void *memset(void *d, int c, unsigned int n);

extern int nvma_error __asm__("d_0838215c");

struct nvma_rm_dev {
    char pad0[36];
    int client;
    long handle;
    char pad2c[0x2d4 - 44];
    unsigned int caps;
    int base;
    char pad2dc[0x300 - 0x2dc];
    int hw;
};

struct nvma_heap {
    unsigned char mask;
    unsigned char val;
    char pad2[2];
    int type;
};
extern nvma_heap nvma_heaps[] __asm__("d_082c53b8");

struct nvma_mem {
    unsigned char id;
    char pad1[3];
    int offset;
    int handle;
};

int nvma_next_seq(nvma_rm_dev *d) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
void nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");
int nvma_sys_alloc(nvma_rm_dev *d, int size, int handle, int obj, int flag) __asm__("FUN_081505c0");

static inline int nvma_heap_try(nvma_rm_dev *d, nvma_heap *e, int size, int h, int *offset)
{
    int m[24];
    if ((e->mask & d->caps) != e->val)
        return 0;
    memset(m, 0, sizeof(m));
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = 2;
    m[6] = 0xf00;
    m[7] = h;
    m[8] = e->type;
    m[9] = 0xc000;
    m[11] = size;
    if (nvma_send(13, m, sizeof(m)))
        return 0;
    *offset = m[14];
    return 1;
}

int nvma_heap_alloc(nvma_rm_dev *d, int heap, int size, nvma_mem *mem) __asm__("FUN_0814ef40");
int nvma_heap_alloc(nvma_rm_dev *d, int heap, int size, nvma_mem *mem)
{
    unsigned char id = mem->id;
    int offset;
    int h = nvma_next_seq(d);
    nvma_heap *e = &nvma_heaps[heap];
    int ok;
    if (__builtin_expect(!id, 0))
        id = 1;
    if (id == 1) {
        ok = nvma_heap_try(d, e, size, h, &offset);
    } else {
        id = 1;
        ok = nvma_heap_try(d, e, size, h, &offset);
    }
    if (!ok)
        return 0;
    mem->handle = h;
    mem->offset = offset;
    mem->id = id;
    return 1;
}
