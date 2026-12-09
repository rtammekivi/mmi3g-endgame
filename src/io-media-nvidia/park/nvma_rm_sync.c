/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-cprop-registers */
struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d4 - 44];
    long flags;
    int x2d8;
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

int nvma_rm_sync(struct nvma_rm_dev *d) __asm__("FUN_081504e0");
int nvma_rm_sync(struct nvma_rm_dev *d)
{
    int (*snd)(int, void *, int) = nvma_send;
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
    if (snd(9, p, 32))
        return 0;
    n[3] = 2;
    d->x2d8 = m.offset;
    n[8] = 0;
    n[1] = d->handle;
    n[2] = 1;
    n[4] = 0;
    n[5] = 0x85;
    n[0] = d->client;
    n[7] = m.size >> 32;
    n[6] = 0;
    if (snd(15, n, 36))
        return 0;
    if (!(d->flags & 2)) {
        n[2] = 2;
        if (snd(15, n, 36))
            return 0;
    }
    return 1;
}
