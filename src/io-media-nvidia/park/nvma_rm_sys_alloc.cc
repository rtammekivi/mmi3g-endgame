/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
typedef unsigned long long u64;

struct nvma_free_msg {
    int client;
    int parent;
    int handle;
};

struct nvma_alloc_msg {
    int client;
    int parent;
    int handle;
    int flags;
    unsigned offset[2];
    unsigned size[2];
};

struct nvma_ctx_msg {
    int client;
    int parent;
    int obj;
    int cls;
    int flags;
    int mem;
    int offset;
    volatile u64 limit;
};

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
};

int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
int nvma_rm_free(int op, void *msg) __asm__("FUN_0815b060");

int nvma_sys_alloc(nvma_rm_dev *d, unsigned size, int h, int obj, int flag) __asm__("FUN_081505c0");
int nvma_sys_alloc(nvma_rm_dev *d, unsigned size, int h, int obj, int flag)
{
    nvma_alloc_msg m;
    nvma_ctx_msg n;
    int ret;
    u64 zero = 0;
    size = ((size + 0xfff) & ~0xfff) - 1;
    m.client = d->client;
    m.parent = d->handle;
    m.handle = h;
    m.flags = ((flag & 1) << 12) | 16;
    m.offset[0] = zero;
    m.offset[1] = 0;
    m.size[0] = size;
    m.size[1] = 0;
    if (nvma_send(10, &m, sizeof m))
        goto fail;
    n.client = d->client;
    n.parent = d->handle;
    n.obj = obj;
    n.cls = 2;
    n.flags = 0;
    n.mem = h;
    n.offset = 0;
    n.limit = size;
    if (__builtin_expect(nvma_send(15, &n, 36), 0)) {
        nvma_free_msg f;
        f.client = d->client;
        f.parent = d->handle;
        f.handle = h;
        nvma_rm_free(10, &f);
        goto fail;
    }
    ret = m.offset[0];
    goto out;
fail:
    ret = 0;
out:
    return ret;
}
