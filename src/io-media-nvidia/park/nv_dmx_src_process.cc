/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= */
/* asmtree-syms: __fpscr_values=0x0837a6b4 __fixsfdi=0x08045804 __udivsi3_i4=0x0804548c __divdi3=0x08045630 */
static inline bool NV_FAILED(int r) { return r < 0; }

extern const long long nv_time_invalid __asm__("d_082a6a18");

struct NvBuf;
struct NvBufVt {
    void *v0;
    int (*release)(NvBuf *b);
};
struct NvBuf {
    NvBufVt *vt;
    char pad4[0xc];
    unsigned len;
    long long pts;
};

struct NvPtr {
    NvBuf *m_pT;
    NvBuf *get() { return m_pT; }
    void Release()
    {
        NvBuf *p = m_pT;
        if (p) {
            m_pT = 0;
            p->vt->release(p);
        }
    }
};

struct NvDmxCtl {
    virtual void v0();
    virtual void v1();
    virtual int put_a(NvBuf *b);
    virtual int put_b(NvBuf *b);
    virtual void v4();
    virtual void done();
    virtual void fail(int r);
};

struct NvDmxBase {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual int find(long long t, long long *out, long long cur);
    char pad4[0x44];
    float speed;
    char pad4c[0x30];
};

struct NvDmxHost {
    int x0[3];
    NvDmxCtl *ctl;
    int PutA(NvBuf *b) { return ctl->put_a(b); }
    int PutB(NvBuf *b) { return ctl->put_b(b); }
    void Done() { ctl->done(); }
    void Fail(int r) { ctl->fail(r); }
};

struct NvDmxSrc : NvDmxBase, NvDmxHost {
    char demux[0x994];
    char ev[0x1c];
    char queue[0x68];
    NvPtr pa;
    NvPtr pb;
    unsigned long long dur;
    long long step;
    unsigned skip;
    int trick;
    int done;
    int has_audio;
    int fourcc;
    char pad[0x428];
    unsigned rate;
    long long t;
    int process() __asm__("FUN_080f8d20");
};

int nv_dmx_process(void *d, NvDmxSrc *s) __asm__("FUN_08113fc0");
void nv_src_stop(NvDmxSrc *s, int x) __asm__("FUN_080f77a0");

int NvDmxSrc:: process()
{
    register int pin_d0 __asm__ ("r14");
    register int pin_d1 __asm__ ("r8");
    register int pin_d2 __asm__ ("r2");
    register int pin_d3 __asm__ ("r14");
    register int pin_d4 __asm__ ("r8");
    register int pin_d5 __asm__ ("r14");
    long long pos = nv_time_invalid;
    int seek = 0;
    int r;

    if (__builtin_expect(pa.get() != 0, 1)) {
        pos = pa.get()->pts;
        r = PutA(pa.get());
        if (r == (int)0x80000012)
            return 0;
        if (NV_FAILED(r)) {
            pa.Release();
            Fail(r);
            nv_src_stop(this, 0);
            return 1;
        }
        __asm__ volatile ("" : "=r" (pin_d1));
        pa.Release();
        if (trick)
            seek = 1;
    }
    if (pb.get()) {
        pos = pb.get()->pts;
        __asm__ volatile ("" : "=r" (pin_d3));
        if (__builtin_expect(trick, 1)) {
            unsigned q = pb.get()->len * 90 / (rate / 8000);
            __asm__ volatile ("" : "=r" (pin_d2));
            __asm__ ("" : : "r" (pin_d3));
            float f = speed;
            if (f < 0.0)
                f = -f;
                __asm__ ("" : : "r" (pin_d1));
            step = (unsigned long long)q * (long long)f;
        }
        if (!trick && speed > 1.0) {
            if (--skip != 0) {
                pb.Release();
                return 1;
            }
            float f = speed;
            if (f < 0.0)
                f = -f;
            skip = (unsigned)(f + 0.99);
            __asm__ ("" : : "r" (pin_d2));
        }
        r = PutB(pb.get());
        if (r == (int)0x80000012)
            return 0;
        __asm__ volatile ("" : "=r" (pin_d0));
        if (NV_FAILED(r)) {
            __asm__ ("" : : "r" (pin_d0));
            pb.Release();
            Fail(r);
            nv_src_stop(this, 0);
            return 1;
        }
        pb.Release();
        if (trick && !fourcc)
            seek = 1;
            __asm__ volatile ("" : "=r" (pin_d4));
    }
    if (seek) {
        if (speed < 0.0) {
            for (;;) {
                long long out;
                if (pos - step <= 0)
                    goto done;
                if (find(pos - step, &out, pos))
                    goto done;
                if (out < pos)
                    break;
                pos -= step;
                __asm__ ("" : : "r" (pin_d4));
            }
        } else if (speed > 0.0) {
            for (;;) {
                long long out;
                if (pos + step >= t * 9 / 100)
                    goto done;
                if (find(pos + step, &out, pos))
                    goto done;
                if (out > pos)
                    break;
                pos += step;
            }
        }
        __asm__ volatile ("" : "=r" (pin_d5));
    }
    r = nv_dmx_process(demux, this);
    if (r == (int)0x80000012)
        return 0;
    if (r == (int)0x8000001c)
        goto done;
    if (r >= 0)
        return 1;
    __asm__ ("" : : "r" (pin_d5));
    Fail(r);
    nv_src_stop(this, 0);
    return 1;
done:
    Done();
    nv_src_stop(this, 0);
    return 1;
}
