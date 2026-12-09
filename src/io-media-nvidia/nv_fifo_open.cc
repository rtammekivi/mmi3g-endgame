/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -fno-strict-aliasing */
#define NV_START(f, subch, method, n)                                                                                  \
    do {                                                                                                               \
        if ((f)->free <= (n))                                                                                          \
            nv_fifo_wait((f), (n));                                                                                    \
        (f)->buf[(f)->put++] = ((n) << 18) | ((subch) << 13) | (method);                                              \
        (f)->free -= (n) + 1;                                                                                          \
    } while (0)
#define NV_OUT(f, v) ((f)->buf[(f)->put++] = (v))

struct nv_channel {
    char pad0[72];
    unsigned int get;
};

struct nv_fifo {
    void *dev;
    int chid;
    nv_channel *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
    char pad20[40 - 32];
    unsigned long long done;
    unsigned long long base;
};

struct nv_fifo_ops {
    void (*yield)(void *dev);
    void *pad4[4];
    nv_fifo *(*create)(void *dev);
    void (*destroy)(nv_fifo *f);
    void *pad1c[7];
    int (*bind)(void *dev, int chid, int subch);
};
extern nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");

nv_fifo *nv_fifo_open(void *dev, int size) __asm__("FUN_0814b2c0");
nv_fifo *nv_fifo_open(void *dev, int size)
{
    nv_fifo *f = nv_fifo_ops_obj.create(dev);
    if (!f)
        return 0;
    if (__builtin_expect(!nv_fifo_ops_obj.bind(dev, f->chid, 1) || !nv_fifo_ops_obj.bind(dev, f->chid, 2) ||
                             !nv_fifo_ops_obj.bind(dev, f->chid, 4) || !nv_fifo_ops_obj.bind(dev, f->chid, 5),
                         0)) {
        nv_fifo_ops_obj.destroy(f);
        return 0;
    }
    NV_START(f, 0, 0x50, 1);
    NV_OUT(f, 0);
    NV_START(f, 0, 0x60, 1);
    NV_OUT(f, 4);
    nv_fifo_kick(f);
    return f;
}
