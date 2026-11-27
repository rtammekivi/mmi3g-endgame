/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: atexit=0x08045b1c _ZdaPv=0x08045984 */
extern "C" int atexit(void (*f)(void));
extern "C" void _ZdaPv(void *p);

struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");

struct NvRect {
    int x;
    int y;
    int w;
    int h;
};

struct INvTarget {
    virtual int v0();
    virtual int Release();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int m15(NvRect r);
    virtual int m16(int a, int b, int c);
    virtual int m17(int a, int b, int c);
    virtual int m18(int a, int b, int c);
    virtual int m19(int a, int b, int c);
    virtual int m20(int a, int b, int c);
    virtual int m21(int a, int b, int c);
    virtual int m22(int a, int b, int c);
    virtual int m23(int a, int b, int c);
    virtual int m24(int a, int b, int c);
    virtual int m25(int a, int b, int c);
    virtual int m26(int a, int b, int c);
    virtual int m27(int a, int b, int c);
    virtual int m28(int a, int b, int c);
};

struct CNvSpyServer {
    void *vt;
    INvTarget *target;
};

int nv_spy_server_detach(CNvSpyServer *s) __asm__("FUN_0816c900");
int nv_spy_server_detach(CNvSpyServer *s)
{
    if (s->target) {
        s->target->Release();
        s->target = 0;
    }
    return 0;
}

int nv_spy_server_m15(CNvSpyServer *s, NvRect rc) __asm__("FUN_0816c940");
int nv_spy_server_m15(CNvSpyServer *s, NvRect rc)
{
    INvTarget *t = s->target;
    int r = 0x8000000a;
    if (t)
        r = t->m15(rc);
    return r;
}

#define NV_SPY_FWD(n, addr) \
    int nv_spy_server_m##n(CNvSpyServer *s, int a, int b, int c) __asm__(addr); \
    int nv_spy_server_m##n(CNvSpyServer *s, int a, int b, int c) \
    { \
        INvTarget *t = s->target; \
        int r = 0x8000000a; \
        if (t) \
            r = t->m##n(a, b, c); \
        return r; \
    }

NV_SPY_FWD(16, "FUN_0816c980")
NV_SPY_FWD(17, "FUN_0816c9a0")
NV_SPY_FWD(18, "FUN_0816c9c0")
NV_SPY_FWD(19, "FUN_0816c9e0")
NV_SPY_FWD(20, "FUN_0816ca00")
NV_SPY_FWD(21, "FUN_0816ca20")
NV_SPY_FWD(22, "FUN_0816ca40")
NV_SPY_FWD(23, "FUN_0816ca60")
NV_SPY_FWD(24, "FUN_0816ca80")
NV_SPY_FWD(26, "FUN_0816caa0")
NV_SPY_FWD(28, "FUN_0816cac0")

extern CNvSpyServer nv_spy_server_obj __asm__("d_08382394");
extern char nv_spy_server_guard __asm__("d_0838238c");

void nv_spy_server_ctor(CNvSpyServer *s) __asm__("FUN_0816c5a0");
void nv_spy_server_dtor(CNvSpyServer *s) __asm__("FUN_0816c680");
void nv_spy_server_tcf(void) __asm__("FUN_0816cba0");

CNvSpyServer *nv_spy_server_get(void) __asm__("FUN_0816cae0");
CNvSpyServer *nv_spy_server_get(void)
{
    if (__builtin_expect(nv_spy_server_guard == 0, 0)) {
        nv_spy_server_ctor(&nv_spy_server_obj);
        nv_spy_server_guard = 1;
        atexit(nv_spy_server_tcf);
    }
    return &nv_spy_server_obj;
}

void nv_spy_trace_tcf(void) __asm__("FUN_0816cb40");
void nv_spy_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
extern char nv_mutex_obj __asm__("d_08380ee0");

void nv_spy_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void nv_spy_server_tcf(void)
{
    nv_spy_server_dtor(&nv_spy_server_obj);
}
