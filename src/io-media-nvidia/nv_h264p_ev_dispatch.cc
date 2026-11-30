/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fd_sps {
    int w[0x5a4 / 4];
};

struct fd_pps {
    int w[0x1dc / 4];
};

struct fd_slice {
    int w[0xc1c / 4];
};

struct fd_event {
    int type;
    unsigned handle;
    fd_pps pps;
    fd_slice slice;
    fd_sps sps;
    int x13a4[4];
    int a;
    int b;
    void *bufs[3];
};

struct fd_queue;
struct fd_dec;

int fd_get(fd_queue *q, fd_event *ev, int timeout) __asm__("FUN_081d4be0");
void fd_dec_sps(fd_dec *d, fd_sps *sps) __asm__("FUN_081e6240");
void fd_dec_slice(fd_dec *d, fd_pps *pps, fd_slice *slice, void *b0, void *b1, void *b2) __asm__("FUN_081e6360");
void fd_dec_pps(fd_dec *d, fd_slice *slice) __asm__("FUN_081e66a0");
void fd_dec_pair(fd_dec *d, int a, int b) __asm__("FUN_081e6700");
void fd_dec_end(fd_dec *d) __asm__("FUN_081e6800");
void fd_dec_eos(fd_dec *d) __asm__("thunk_FUN_081e6a60");
void fd_dec_flush(fd_dec *d) __asm__("FUN_081e6a60");

struct fd_threading {
    virtual void m0();
    virtual void m1();
    virtual void m2();
    virtual void m3();
    virtual void m4();
    virtual void m5();
    virtual void m6();
    virtual int signal(unsigned ev);
};

fd_threading *fd_threading_get(void) __asm__("FUN_08162ee0");
extern unsigned fd_no_event __asm__("d_082b5314");

struct fd_ctx {
    char pad0[0x4f04];
    int pending;
    char pad4f08[0x7d74 - 0x4f08];
    int busy;
};

struct fd_parser {
    int x0;
    int x4;
    char pad0[60];
    fd_ctx ctx;
};

static inline fd_queue *fd_q(fd_parser *p)
{
    return (fd_queue *)((char *)p + 0x7dd8);
}

static inline fd_dec *fd_d(fd_parser *p)
{
    return (fd_dec *)((char *)p + 0x4ffc);
}

int fd_dispatch(fd_parser *p) __asm__("FUN_081d4360");
int fd_dispatch(fd_parser *p)
{
    fd_event ev;

    if (!fd_get(fd_q(p), &ev, 0))
        return 0;
    if (ev.type == 3) {
        fd_ctx *c = &p->ctx;
        if (c->pending == 0) {
            if (c->busy == 0)
                fd_dec_pair(fd_d(p), ev.a, ev.b);
            return 1;
        }
    }
    if (ev.type == 1 && p->ctx.pending == 0) {
        fd_dec_slice(fd_d(p), &ev.pps, &ev.slice, ev.bufs[0], ev.bufs[1], ev.bufs[2]);
        return 1;
    }
    if (ev.type == 0 && p->ctx.pending == 0) {
        fd_dec_sps(fd_d(p), &ev.sps);
        return 1;
    }
    if (ev.type == 2 && p->ctx.pending == 0) {
        fd_dec_pps(fd_d(p), &ev.slice);
        return 1;
    }
    if (ev.type == 4) {
        fd_dec_end(fd_d(p));
        return 1;
    }
    if (ev.type == 5) {
        fd_dec_eos(fd_d(p));
        return 1;
    }
    if (ev.type == 6) {
        fd_dec_flush(fd_d(p));
        if (ev.handle != fd_no_event)
            fd_threading_get()->signal(ev.handle);
    }
    return 1;
}
