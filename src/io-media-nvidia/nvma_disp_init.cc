/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
extern int nvma_error __asm__("d_0838215c");

struct nvma_rm {
    char pad0[36];
    int client;
    int handle;
};

struct nvma_disp_buf {
    int x0;
    int addr;
    int pad8[3];
};

struct nvma_disp;
struct nvma_disp_ops {
    void *pad0[7];
    int (*release)(nvma_disp *d);
};
extern nvma_disp_ops nvma_disp_ops_obj __asm__("d_082c5474");

struct nvma_mem_msg {
    int client;
    int parent;
    int handle;
    int size;
    int addr;
    int x14;
    int limit;
    int x1c;
};

struct nvma_dma_msg {
    int client;
    int parent;
    int handle;
    int flags;
    int x10;
    int mem;
    int x18;
    int limit;
    int x20;
};

struct nvma_obj_msg {
    int client;
    int parent;
    int handle;
    int x0c;
};

struct nvma_ctl_msg {
    int a[7];
};

struct nvma_disp {
    char pad0[32];
    nvma_rm *rm;
    unsigned short x24;
    unsigned short x26;
    unsigned short x28;
    char pad2a[60 - 42];
    int x3c;
    int x40;
    int *x44;
    unsigned short x48;
    unsigned char n;
    char pad4b;
    nvma_disp_buf *bufs;
    int x50;
    int x54;
    int x58;
    char pad5c[8];
    int h[11];
};

int nvma_next_seq(nvma_rm *rm) __asm__("FUN_08152020");
int nvma_send(int op, void *m, int size) __asm__("FUN_0815a4a0");
int nvma_rm_control(int client, int handle, int op, void *msg) __asm__("FUN_0815b940");

int nvma_disp_init(nvma_disp *d) __asm__("FUN_0814fde0");
int nvma_disp_init(nvma_disp *d)
{
    nvma_rm *rm = d->rm;
    if (d->n > 5) {
        nvma_error = 6;
        return 0;
    }
    int mem = nvma_next_seq(rm);
    int dma = nvma_next_seq(rm);
    nvma_mem_msg m = { 0 };
    m.client = rm->client;
    m.parent = rm->handle;
    m.handle = mem;
    m.size = 16;
    m.limit = 0xfff;
    if (nvma_send(10, &m, sizeof(m))) {
        nvma_error = 3;
        return 0;
    }
    d->x3c = mem;
    d->x50 = m.addr;
    d->x54 = m.addr + 16;
    nvma_dma_msg k = { 0 };
    k.client = rm->client;
    k.parent = rm->handle;
    k.handle = dma;
    k.flags = 2;
    k.x10 = 0;
    k.mem = mem;
    k.x18 = 0;
    k.limit = 0xfff;
    if (nvma_send(15, &k, sizeof(k)))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    d->x40 = dma;
    nvma_obj_msg o = { 0 };
    o.client = rm->client;
    o.parent = rm->handle;
    if (nvma_send(14, &o, sizeof(o)))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    d->x58 = o.handle;
    int i;
    nvma_ctl_msg q = { { 0 } };
    q.a[0] = d->x44[1];
    q.a[1] = 0;
    q.a[2] = 0;
    q.a[3] = o.handle;
    q.a[4] = dma;
    for (i = 0; i <= 10; i++) {
        q.a[5] = i * 16;
        if (nvma_rm_control(rm->client, rm->handle, 4, &q))
        {
            nvma_disp_ops_obj.release(d);
            nvma_error = 3;
            return 0;
        }
        d->h[i] = q.a[6];
    }
    nvma_ctl_msg p = { { 0 } };
    p.a[0] = 0;
    p.a[1] = 2;
    p.a[2] = d->x28;
    if (nvma_rm_control(rm->client, rm->handle, 13, &p))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    p.a[1] = 1;
    p.a[2] = d->n * 2;
    if (nvma_rm_control(rm->client, rm->handle, 13, &p))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    p.a[1] = 3;
    p.a[2] = d->x24 | (d->x26 << 16);
    if (nvma_rm_control(rm->client, rm->handle, 13, &p))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    p.a[1] = 4;
    p.a[2] = d->x24 | (d->x26 << 16);
    if (nvma_rm_control(rm->client, rm->handle, 13, &p))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    p.a[1] = 6;
    p.a[2] = d->h[0];
    if (nvma_rm_control(rm->client, rm->handle, 13, &p))
    {
        nvma_disp_ops_obj.release(d);
        nvma_error = 3;
        return 0;
    }
    p.a[1] = 5;
    for (i = 0; i < d->n; i++) {
        p.a[4] = 1;
        p.a[2] = i * 2;
        p.a[3] = d->bufs[i].addr;
        p.a[5] = d->x48 * 2 | 0x20000;
        p.a[6] = d->h[1 + i * 2];
        if (nvma_rm_control(rm->client, rm->handle, 13, &p))
        {
            nvma_disp_ops_obj.release(d);
            nvma_error = 3;
            return 0;
        }
        p.a[2]++;
        p.a[3] += d->x48;
        p.a[5] = d->x48 * 2 | 0x1010000;
        p.a[6] = d->h[2 + i * 2];
        if (nvma_rm_control(rm->client, rm->handle, 13, &p))
        {
            nvma_disp_ops_obj.release(d);
            nvma_error = 3;
            return 0;
        }
    }
    return 1;
}
