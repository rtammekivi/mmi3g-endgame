/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI7spy_entEC1Ej=FUN_0816cbc0,_ZN8hc_QueueI7spy_entED1Ev=FUN_0816cd40 -lsda=FUN_0816cbc0=d_0837c63e,FUN_0816cd40=d_0837c648 */
/* asmtree-syms: atexit=0x08045b1c _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc */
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

struct hc_Mutex {
    int d[2];
    hc_Mutex();
    ~hc_Mutex();
};
__asm__(".set _ZN8hc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8hc_MutexD1Ev, FUN_08165400");

struct hc_Sem {
    int d[2];
    hc_Sem(unsigned init, unsigned max);
    ~hc_Sem();
};
__asm__(".set _ZN6hc_SemC1Ejj, FUN_08165c00");
__asm__(".set _ZN6hc_SemD1Ev, FUN_08165d00");

struct hc_QListener;

template <class T> struct hc_Queue {
    T *buf;
    hc_Mutex mutex;
    hc_Sem free_sem;
    hc_Sem used_sem;
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    hc_QListener *listener;
    hc_Queue(unsigned n);
    hc_Queue(hc_QListener *l, unsigned n);
    ~hc_Queue();
};

template <class T> hc_Queue<T>::hc_Queue(unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = 0;
    buf = new T[n];
}

template <class T> hc_Queue<T>::hc_Queue(hc_QListener *l, unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = l;
    buf = new T[n];
}

template <class T> hc_Queue<T>::~hc_Queue()
{
    if (buf)
        delete[] buf;
}
struct spy_ent {
    int a, b, c;
    spy_ent()
    {
        b = 0;
        c = 0;
        a = 0;
    }
};

template hc_Queue<spy_ent>::hc_Queue(unsigned n);
template hc_Queue<spy_ent>::~hc_Queue();
