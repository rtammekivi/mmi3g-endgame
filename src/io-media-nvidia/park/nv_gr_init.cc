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
    void *ch;
    char padc[20 - 12];
    int put;
    int free;
    unsigned int *buf;
};

struct nv_gr;

struct nv_fifo_ops {
    void *pad0[4];
    int (*create_obj)(nv_gr *g, int chid, int cls, int *handle);
};
extern nv_fifo_ops nv_fifo_ops_obj __asm__("d_082c5438");

struct nv_gr_ops {
    char pad0[12];
    unsigned int flags;
    char pad10[24 - 16];
    nv_fifo *fifo;
    int pitch;
    char pad20[48 - 32];
    int (*bind)(nv_fifo *f);
    void *load;
    void *store;
    void *submit;
};

struct nv_gr_surf_ops {
    char pad0[8];
    void *f8;
    void *fc;
    void *f10;
    char pad14[48 - 20];
    void *f30;
};

struct nv_gr_sync_ops {
    char pad0[8];
    void *set_dst;
    void *release;
};

struct nv_gr {
    char pad0[60];
    int ready;
    nv_gr_ops ops;
    char pad[0x2fc - 128];
    nv_gr_sync_ops sync;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
int nv_gr_bind(nv_fifo *f) __asm__("FUN_08154e00");
void nv_gr_load(void) __asm__("FUN_08153920");
void nv_gr_store(void) __asm__("FUN_08154060");
void nv_gr_submit(void) __asm__("FUN_08160e80");
void nv_gr_surf8(void) __asm__("FUN_08162e80");
void nv_gr_surfc(void) __asm__("FUN_08161a20");
void nv_gr_surf10(void) __asm__("FUN_08154a80");
void nv_gr_surf30(void) __asm__("FUN_08154c80");
void pb_set_dst(void) __asm__("FUN_0814ba20");
void pb_sync_release(void) __asm__("FUN_0814bb00");

int nv_gr_init(nv_gr *g) __asm__("FUN_08153560");
int nv_gr_init(nv_gr *g)
{
    nv_gr_ops *ops = &g->ops;
    nv_fifo *f = ops->fifo;
    int handle;
    if (!nv_fifo_ops_obj.create_obj(g, f->chid, 0x1796, &handle))
        return 0;
    if (!nv_gr_bind(ops->fifo))
        return 0;
    if (!nv_fifo_ops_obj.create_obj(g, f->chid, 100, &handle))
        return 0;
    NV_START(f, 7, 0, 1);
    NV_OUT(f, handle);
    NV_START(f, 7, 0x184, 1);
    NV_OUT(f, 1);
    NV_START(f, 7, 0x1a0, 1);
    NV_OUT(f, ops->pitch);
    NV_START(f, 7, 0x3e0, 4);
    NV_OUT(f, 1);
    NV_OUT(f, 3);
    NV_OUT(f, 4);
    NV_OUT(f, 0);
    { register void (*k)(nv_fifo *) __asm__ ("r0") = nv_fifo_kick; __asm__ ("" : "+r" (k)); k(f); }
    ops->load = (void *)nv_gr_load;
    g->sync.set_dst = (void *)pb_set_dst;
    unsigned fl = ops->flags;
    ops->bind = nv_gr_bind;
    ops->store = (void *)nv_gr_store;
    ops->submit = (void *)nv_gr_submit;
    ((nv_gr_surf_ops *)((char *)g + 124))->f8 = (void *)nv_gr_surf8;
    ((nv_gr_surf_ops *)((char *)g + 124))->fc = (void *)nv_gr_surfc;
    ((nv_gr_surf_ops *)((char *)g + 124))->f10 = (void *)nv_gr_surf10;
    ((nv_gr_surf_ops *)((char *)g + 124))->f30 = (void *)nv_gr_surf30;
    g->sync.release = (void *)pb_sync_release;
    g->ready = 1;
    ops->flags = fl | 1;
    return 1;
}
