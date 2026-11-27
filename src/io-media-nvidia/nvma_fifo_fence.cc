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

struct nv_owner {
    char pad0[88];
    nv_fifo *fifo;
    char pad5c[0x2c8 - 92];
    int active;
};

struct nv_sync {
    char pad0[28];
    nv_owner *owner;
    char pad20[68 - 32];
    unsigned int pending;
    unsigned long long read_fence;
    unsigned long long write_fence;
};

void nv_fifo_wait(nv_fifo *f, int n) __asm__("FUN_081518e0");
void nv_fifo_kick(nv_fifo *f) __asm__("FUN_081519a0");
unsigned long long nv_fifo_fence(nv_fifo *f) __asm__("FUN_0814b960");

void nv_fifo_wait_fence(nv_fifo *f, unsigned long long fence) __asm__("FUN_0814b0c0");
void nv_fifo_wait_fence(nv_fifo *f, unsigned long long fence)
{
    if (f->done < fence) {
        while (f->done = f->ch->get + f->base, f->done < fence)
            nv_fifo_ops_obj.yield(f->dev);
    }
}

void nv_sync_mark(nv_sync *s, unsigned int flags) __asm__("FUN_0814b140");
void nv_sync_mark(nv_sync *s, unsigned int flags)
{
    nv_owner *o = s->owner;
    nv_fifo *f = o->fifo;
    if (!o->active)
        return;
    unsigned long long fence = nv_fifo_fence(f);
    s->pending |= flags;
    if (flags & 1)
        s->read_fence = fence;
    if (flags & 2)
        s->write_fence = fence;
    NV_START(f, 2, 0x50, 1);
    NV_OUT(f, fence);
    nv_fifo_kick(f);
}

void nv_sync_wait(nv_sync *s, unsigned int flags) __asm__("FUN_0814b220");
void nv_sync_wait(nv_sync *s, unsigned int flags)
{
    nv_owner *o = s->owner;
    nv_fifo *f = o->fifo;
    if (!o->active)
        return;
    if ((s->pending & 1) && (flags & 1)) {
        nv_fifo_wait_fence(f, s->read_fence);
        s->pending &= ~1;
    }
    if ((s->pending & 2) && (flags & 2)) {
        nv_fifo_wait_fence(f, s->write_fence);
        s->pending &= ~2;
    }
}

