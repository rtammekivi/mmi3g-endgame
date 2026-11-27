/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct fz_pev {
    int type;
    char data[0x13c8 - 4];
    fz_pev() {}
    fz_pev(int t) : type(t) {}
};

struct fz_pqueue;

struct fz_pobj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void flush();
    virtual int flush_i();
};

struct fz_psink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void notify(int what);
};

struct fz_pout {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual int end();
};

struct fz_pmb {
    int x0;
    short qp;
};

struct fz_pstate {
    fz_psink *sink;
    int pend0;
    short *flags;
    int pend1;
    fz_pmb *mb;
    int pend2;
};

struct fz_pctx {
    char pad0[64];
    fz_pstate st;
    char pad1[0x7d3c - 64 - sizeof(fz_pstate)];
    fz_pout *out;
};

struct fz_pparser {
    int x0;
    fz_pobj *obj() { return (fz_pobj *)((char *)this + 4); }
    int x4;
    char pad0[68 - 8];
    fz_pctx ctx;
    char pad1[0x7dd8 - 68 - sizeof(fz_pctx)];
    char queue[4];
};

int fz_pqueue_put(void *q, fz_pev *ev, int timeout) __asm__("FUN_081d4ae0");
void fz_pqueue_v(void *q, fz_pev *ev, int timeout) __asm__("FUN_081d4ae0");

int fz_flush_pending(fz_pparser *p) __asm__("FUN_081d4660");
void fz_check_qp(fz_pparser *p) __asm__("FUN_081d4720");

int fz_flush_pending(fz_pparser *p)
{
    fz_pev ev;
    ev.type = 4;
    fz_pqueue_put(p->queue, &ev, -1);
    p->obj()->flush();
    fz_pctx *c = &p->ctx;
    c->out->end();
    if (c->st.pend0) {
        c->st.sink->notify(0);
        c->st.pend0 = 0;
    }
    if (c->st.pend1) {
        c->st.sink->notify(1);
        c->st.pend1 = 0;
    }
    if (c->st.pend2) {
        c->st.sink->notify(2);
        c->st.pend2 = 0;
    }
    return 0;
}

void fz_check_qp(fz_pparser *p)
{
    fz_pctx *c = &p->ctx;
    short *qp = &c->st.mb->qp;
    if (*qp >= 0 && *qp <= 25)
        *c->st.flags |= 0x100;
    if (c->st.mb->qp < 0)
        *c->st.flags |= 8;
}
