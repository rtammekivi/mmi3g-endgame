/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct gc_fs {
    int flags;
    int ref_t;
    int ref_b;
    int x12;
    int x16;
    int x20;
    int out_t;
    int out_b;
    char pad32[76 - 32];
    int pts_lo;
    int pts_hi;
    int x84;
};

struct gc_frame_ev {
    long idx;
    union {
        long long pts;
        struct {
            int lo;
            int hi;
        } p;
    };
    long long x12;
    long long x20;
    long x28;
    unsigned long long prev;
    unsigned long long ts;
    gc_frame_ev(int i) { __builtin_memset(this, 0, 32); idx = i; }
};

struct gc_sink {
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
    virtual int Output(gc_frame_ev *ev);
};

struct gc_dpb {
    int vt;
    gc_sink *sink;
    char pad8[0x103c - 8];
    int idr;
    int ref_idc;
    int nal_type;
    int hold;
    int count;
    gc_fs fs[17];
    gc_fs *cur;
    int x162c;
    int out_idx;
    int x1634;
    int x1638;
    unsigned int dur;
    unsigned long long ts;
};

void gc_dpb_output(gc_dpb *d, int idx, int structure, int poc) __asm__("FUN_081e0280");

void gc_dpb_output(gc_dpb *d, int idx, int structure, int poc)
{
    if (structure != 3)
        return;
    if (d->hold)
        return;
    d->fs[idx].x84 = 1;
    gc_frame_ev ev(idx);
    ev.p.lo = d->fs[idx].pts_lo;
    ev.p.hi = d->fs[idx].pts_hi;
    ev.prev = d->ts;
    d->ts += d->dur;
    ev.ts = d->ts;
    if (ev.ts)
        ev.ts--;
    d->sink->Output(&ev);
}
