/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nv_fifo {
    void *dev;
    int chid;
    char pad8[20 - 8];
    int put;
    int free;
    unsigned int *buf;
};

struct nvma_ops {
    void *pad0[8];
    int (*release)(void *dev, void *mem);
};
extern nvma_ops nvma_ops_obj __asm__("d_082c53f8");

struct nvma_rpc_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[88 - 44];
    nv_fifo *fifo;
};

struct nvma_buf {
    char pad0[14];
    short busy;
};

struct nvma_dec {
    char pad0[32];
    nvma_rpc_dev *dev;
    char pad24;
    unsigned char id;
    unsigned char cur;
    char pad27[56 - 39];
    unsigned char state;
    char pad39[3];
    char mem[84 - 60];
    nvma_buf *bufs[6];
    int handles[6];
};

struct nvma_ctx {
    char pad0[156];
    int x9c;
};

struct nvma_pos {
    int a;
    int b;
};

struct nvma_decode_msg {
    int id;
    int chid;
    int fence;
    int one;
    int ctx;
    int mode;
    nvma_pos pos;
    int x20;
    int handle;
};

struct nvma_reset_msg {
    int id;
    int chid;
    int zero;
    int op;
    int size;
    int one;
    int zero2;
};

struct nvma_state_msg {
    int id;
    int arg;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");
void nvma_dev_unref(nv_fifo *f) __asm__("FUN_0814bd40");
int nvma_rm_control(int client, int handle, int op, void *msg) __asm__("FUN_0815b940");

void nvma_dec_submit(nvma_ctx *c, nvma_dec *d, nvma_pos *pos) __asm__("FUN_0814ea00");
void nvma_dec_submit(nvma_ctx *c, nvma_dec *d, nvma_pos *pos)
{
    nvma_rpc_dev *dev = d->dev;
    nv_fifo *f = dev->fifo;
    unsigned char cur = d->cur;
    unsigned char id = d->id;
    nvma_decode_msg m;
    d->bufs[cur]->busy = 1;
    unsigned int fence = nv_fifo_fence(f);
    NV_START(f, 0, 0x50, 1);
    NV_OUT(f, fence);
    nv_fifo_kick(f);
    m.id = id;
    m.chid = f->chid;
    m.fence = fence;
    m.one = 1;
    m.ctx = c->x9c;
    m.handle = d->handles[cur];
    m.mode = 4;
    if (pos) {
        m.mode = 6;
        m.pos = *pos;
    }
    nvma_rm_control(dev->client, dev->handle, 3, &m);
}

void nvma_dec_reset(nvma_dec *d) __asm__("FUN_0814eb20");
void nvma_dec_reset(nvma_dec *d)
{
    nvma_rpc_dev *dev = d->dev;
    nvma_reset_msg m;
    nv_fifo *f = dev->fifo;
    m.id = d->id;
    m.chid = f->chid;
    m.zero = 0;
    m.op = 0x81;
    m.size = m.id << 10;
    m.one = 1;
    m.zero2 = 0;
    nvma_rm_control(dev->client, dev->handle, 7, &m);
}

int nvma_dec_destroy(nvma_dec *d) __asm__("FUN_0814eb80");
int nvma_dec_destroy(nvma_dec *d)
{
    nvma_rpc_dev *dev = d->dev;
    nvma_state_msg m;
    nvma_dev_unref(dev->fifo);
    m.id = d->id;
    m.arg = 0;
    nvma_rm_control(dev->client, dev->handle, 0xd1, &m);
    nvma_ops_obj.release(dev, d->mem);
    return 1;
}

int nvma_dec_set_state(nvma_dec *d, unsigned char state) __asm__("FUN_0814ebe0");
int nvma_dec_set_state(nvma_dec *d, unsigned char state)
{
    nvma_rpc_dev *dev = d->dev;
    nvma_state_msg m;
    if (d->state != state) {
        m.id = d->id;
        m.arg = 3;
        if (nvma_rm_control(dev->client, dev->handle, state ? 0xd1 : 0xd0, &m))
            return 0;
        d->state = state;
    }
    return 1;
}
