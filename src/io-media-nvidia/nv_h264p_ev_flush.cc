/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fz_event {
    int type;
    unsigned handle;
    int w[(0x13c8 - 8) / 4];
};

struct fz_queue;

int fz_post(fz_queue *q, fz_event *ev, int timeout) __asm__("FUN_081d4ae0");

struct fz_sink {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void signal();
};

struct fz_wait {
    void *threading;
    unsigned handle_;
    fz_wait(bool manual, bool set);
    ~fz_wait();
    unsigned handle();
    bool wait(int ms);
};

__asm__(".set _ZN7fz_waitC1Ebb, FUN_081658c0");
__asm__(".set _ZN7fz_waitD1Ev, FUN_081659a0");
__asm__(".set _ZN7fz_wait6handleEv, FUN_08165b40");
__asm__(".set _ZN7fz_wait4waitEi, FUN_08165a00");

struct fz_state {
    int x0;
    int active;
    int x8[3];
    int x20;
    int x24;
    int x28;
    int x32;
    int x36;
    int x40;
};

struct fz_ctx {
    char pad0[0x4f04];
    int pending;
    char pad4f08[0x7d3c - 0x4f08];
    fz_state st;
};

struct fz_parser {
    int x0;
    int x4;
    char pad0[60];
    fz_ctx ctx;
};

static inline fz_queue *fz_q(fz_parser *p)
{
    return (fz_queue *)((char *)p + 0x7dd8);
}

static inline fz_sink *fz_snk(fz_parser *p)
{
    return (fz_sink *)((char *)p + 4);
}

int fz_ev_flush(fz_parser *p) __asm__("FUN_081d41e0");
int fz_ev_flush(fz_parser *const p)
{
    fz_wait done(false, false);
    fz_event ev;

    ev.type = 6;
    ev.handle = done.handle();
    fz_post(fz_q(p), &ev, -1);
    fz_snk(p)->signal();
    done.wait(-1);
    fz_ctx *c = &p->ctx;
    c->pending = 0;
    c->st.active = 1;
    c->st.x28 = 0;
    c->st.x24 = 0;
    c->st.x40 = 0;
    c->st.x20 = 0;
    c->st.x36 = 0;
    return 0;
}
