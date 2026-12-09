/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d4 - 44];
    int flags;
    int x2d8;
};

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
    long long offset;
    long long size;
};

int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
int nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");

int nvma_rm_sync(struct nvma_rm_dev *d) __asm__("FUN_081504e0");
int nvma_rm_sync(struct nvma_rm_dev *d)
{
    int n[9];
    struct nvma_alloc_msg m;
    struct nvma_alloc_msg *p = &m;
    d->flags = 1;
    m.handle = 0;
    m.parent = d->handle;
    m.flags = 0x85;
    m.offset = 0;
    m.client = d->client;
    p->size = 0;
    if (nvma_send(9, p, 32))
        return 0;
    n[3] = 2;
    d->x2d8 = m.offset;
    n[0] = d->client;
    n[1] = d->handle;
    n[2] = 1;
    n[4] = 0;
    n[5] = 0x85;
    n[6] = 0;
    n[7] = m.size >> 32;
    n[8] = 0;
    if (nvma_send(15, n, 36))
        return 0;
    if (!(d->flags & 2)) {
        n[2] = 2;
        if (nvma_send(15, n, 36))
            return 0;
    }
    return 1;
}

int nvma_sys_alloc(struct nvma_rm_dev *d, int size, int handle, int obj, int flag) __asm__("FUN_081505c0");
int nvma_sys_alloc(struct nvma_rm_dev *d, int size, int handle, int obj, int flag)
{
    int n[9];
    struct nvma_free_msg f;
    struct nvma_alloc_msg m;
    int limit = ((size + 0xfff) & ~0xfff) - 1;
    m.client = d->client;
    m.parent = d->handle;
    m.handle = handle;
    m.offset = 0;
    m.size = (unsigned int)limit;
    m.flags = ((flag & 1) << 12) | 16;
    if (__builtin_expect(nvma_send(10, &m, 32), 0))
        return 0;
    n[0] = d->client;
    n[1] = d->handle;
    n[2] = obj;
    n[3] = 2;
    n[4] = 0;
    n[5] = handle;
    n[6] = 0;
    n[7] = limit;
    n[8] = 0;
    if (nvma_send(15, n, 36)) {
        f.client = d->client;
        f.parent = d->handle;
        f.handle = handle;
        nvma_rm_free(10, &f);
        return 0;
    }
    return m.offset;
}
