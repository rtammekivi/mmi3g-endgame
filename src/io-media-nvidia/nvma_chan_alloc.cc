/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: memset=0x08045954 calloc=0x08045510 free=0x08045e64 */
extern "C" void *memset(void *d, int c, unsigned int n);
extern "C" void *calloc(unsigned int n, unsigned int size);
extern "C" void free(void *p);

extern int nvma_error __asm__("d_0838215c");

struct nvma_rm_dev {
    char pad0[36];
    int client;
    int handle;
    char pad2c[0x2d8 - 44];
    int base;
    char pad2dc[0x300 - 0x2dc];
    int hw;
};

struct nvma_chan {
    nvma_rm_dev *d;
    int handle;
    int ctl;
    int x12;
    int x16;
    int x20;
    int x24;
    int addr;
    char pad32[60 - 32];
};

int nvma_next_seq(nvma_rm_dev *d) __asm__("FUN_08152020");
int nvma_send(int op, void *msg, int len) __asm__("FUN_0815a4a0");
void nvma_rm_free(int op, void *m) __asm__("FUN_0815b060");
int nvma_sys_alloc(nvma_rm_dev *d, int size, int handle, int obj, int flag) __asm__("FUN_081505c0");


static inline void vram_free(nvma_rm_dev *d, int h)
{
    int m[24];
    memset(m, 0, sizeof(m));
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = 3;
    m[8] = 0xf00;
    m[10] = 1;
    m[13] = h;
    nvma_rm_free(12, m);
}
static inline void sys_free(nvma_rm_dev *d, int h, int o)
{
    int m[24];
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = o;
    nvma_rm_free(3, m);
    m[2] = h;
    nvma_rm_free(10, m);
}
static inline int vram_alloc(nvma_rm_dev *d, int h, int size, int type, int *off)
{
    int m[24];
    memset(m, 0, sizeof(m));
    m[0] = d->client;
    m[1] = d->handle;
    m[2] = 2;
    m[6] = 0xf00;
    m[7] = h;
    m[8] = type;
    m[9] = 0xc000;
    m[11] = size;
    if (nvma_send(13, m, sizeof(m)))
        return 0;
    *off = m[14];
    return 1;
}
nvma_chan *nvma_chan_alloc(nvma_rm_dev *d, unsigned int size) __asm__("FUN_0814f320");
nvma_chan *nvma_chan_alloc(nvma_rm_dev *d, unsigned int size)
{
    int q[10];
    int n[9];
    int off;
    nvma_chan *c = (nvma_chan *)calloc(1, sizeof(*c));
    if (!c) {
        nvma_error = 1;
        return 0;
    }
    c->d = d;
    c->handle = nvma_next_seq(d);
    int h = nvma_next_seq(d);
    int o = nvma_next_seq(d);
    if (d->hw) {
        if (!vram_alloc(d, h, size, 2, &off)) {
            free(c);
            nvma_error = 2;
            return 0;
        }
        c->addr = d->base + off;
        __builtin_memset(n, 0, sizeof(n));
        n[0] = d->client;
        n[1] = d->handle;
        n[2] = o;
        n[3] = 2;
        n[4] = 0;
        n[5] = h;
        n[6] = 0;
        n[7] = size - 1;
        if (nvma_send(15, n, sizeof(n))) {
            vram_free(d, h);
            free(c);
            nvma_error = 2;
            return 0;
        }
    } else {
        c->addr = nvma_sys_alloc(d, size, h, o, 0);
        if (!c->addr) {
            free(c);
            nvma_error = 3;
            return 0;
        }
    }
    q[0] = d->client;
    q[1] = d->handle;
    q[2] = c->handle;
    q[3] = 0x206e;
    q[4] = 0;
    q[5] = o;
    q[6] = 0;
    if (nvma_send(4, q, sizeof(q))) {
        if (d->hw)
            vram_free(d, h);
        else
            sys_free(d, h, o);
        free(c);
        nvma_error = 3;
        return 0;
    }
    c->ctl = q[8];
    c->x12 = 0;
    c->x16 = (size - 0x200) / 4 - 1;
    c->x20 = 0;
    c->x24 = c->x16;
    return c;
}
