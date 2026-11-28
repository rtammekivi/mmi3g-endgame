/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct NvVsMsg {
    NvVsMsg() throw();
    int arg;
    int type;
    int *result;
    unsigned done;
};

struct NvVsNotify {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Notify(int id, int what);
};

struct NvVsScope {
    NvVsNotify *n;
    int what;
    int id;
    NvVsScope(NvVsNotify *nn, int i, int w) : n(nn), what(3), id(i)
    {
        if (n && id != -1)
            n->Notify(id, w);
    }
    ~NvVsScope()
    {
        if (n && id != -1)
            n->Notify(id, what);
    }
};

struct NvVsBuf {
    virtual void addref();
    virtual int release();
};

struct NvVsSignal {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void post(unsigned done);
};

struct NvVsQueue;

struct NvVsMedia {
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual int data(NvVsBuf *b);
    virtual void v23();
    virtual void error(int r);
    virtual void end();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual int drain();
    virtual void v30();
    virtual int busy();
    char pad4[0x48 - 4];
    char cmdq[0x78 - 0x48];
    char inq[0xa8 - 0x78];
    int active;
    int flushed;
    char padb0[8];
    NvVsNotify *notify;
    int id;
    int process(NvVsMsg *m) __asm__("FUN_080e1920");
    int step() __asm__("FUN_080e1300");
};

extern const unsigned nv_no_done __asm__("d_082b5314");

int nv_vs_cmd_get(void *q, NvVsMsg *m, int timeout) __asm__("FUN_080e2300");
int nv_vs_in_peek(void *q, NvVsBuf **b) __asm__("FUN_080e2400");
int nv_vs_in_drop(void *q) __asm__("FUN_080e2460");
NvVsSignal *nv_signal_get(void) __asm__("FUN_08162ee0");

int NvVsMedia::step()
{
    NvVsMsg m;
    int r;
    if (nv_vs_cmd_get(cmdq, &m, 0)) {
        NvVsScope s(notify, id, 0);
        int c = process(&m);
        if (m.result)
            *m.result = c;
        if (m.done != nv_no_done)
            nv_signal_get()->post(m.done);
        return 1;
    }
    if (active && busy())
        return 1;
    NvVsBuf *b;
    if (nv_vs_in_peek(inq, &b)) {
        NvVsScope s(notify, id, 1);
        r = data(b);
        if (r == (int)0x80000012)
            return 0;
        b->release();
        nv_vs_in_drop(inq);
        if (__builtin_expect(r < 0, 0) && r != (int)0x80000013) {
            error(r);
            return 0;
        }
        return 1;
    }
    if (!flushed)
        return 0;
    flushed = 0;
    NvVsScope s(notify, id, 2);
    if (drain() == 0)
        end();
    return 1;
}

__asm__(".set _ZN7NvVsMsgC1Ev, FUN_080e1740");
