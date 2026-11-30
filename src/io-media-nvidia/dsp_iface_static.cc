/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI9dsp_ifcmdEC1Ej=FUN_08142900,_ZN8hc_QueueI9dsp_ifcmdED1Ev=FUN_08142a80 -lsda=FUN_08142900=d_0837c466,FUN_08142a80=d_0837c470 */
/* asmtree-syms: _ZdaPv=0x08045984 atexit=0x08045b1c __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc */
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

struct DspIface {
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
    virtual void start();
    virtual void stop();
    char pad[176];
    int ready;
    int pad2;
    int mode;
};

struct DspIfaceObj {
    char d[0x70];
    char iface[0x10];
};

extern DspIfaceObj dsp_iface_obj __asm__("d_0838206c");
extern char dsp_iface_guard __asm__("d_08382064");

void dsp_iface_ctor(DspIfaceObj *o) __asm__("FUN_08140d60");
void dsp_iface_dtor(DspIfaceObj *o) __asm__("FUN_081413a0");
void dsp_iface_tcf(void) __asm__("FUN_08142780");

int dsp_iface_check(DspIface *d) __asm__("FUN_081426a0");
int dsp_iface_check(DspIface *d)
{
    if (d->ready)
        return 0;
    return 0x8000000a;
}

void *dsp_iface_get(void) __asm__("FUN_081426c0");
void *dsp_iface_get(void)
{
    if (__builtin_expect(dsp_iface_guard == 0, 0)) {
        dsp_iface_ctor(&dsp_iface_obj);
        dsp_iface_guard = 1;
        atexit(dsp_iface_tcf);
    }
    return dsp_iface_obj.iface;
}

void dsp_iface_trace_tcf(void) __asm__("FUN_08142720");
void dsp_iface_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_mutex_destroy(void *m) __asm__("FUN_08165400");
extern char nv_mutex_obj __asm__("d_08380ee0");

void dsp_iface_mutex_tcf(void) __asm__("FUN_08142760");
void dsp_iface_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

void dsp_iface_tcf(void)
{
    dsp_iface_dtor(&dsp_iface_obj);
}

int f_08141660(char *p, int a, int b, int c) __asm__("FUN_08141660");
int f_08141940(char *p, int a, int b, int c) __asm__("FUN_08141940");
int f_08141a40(char *p, int a, int b, int c) __asm__("FUN_08141a40");
int f_081423e0(char *p, int a, int b, int c) __asm__("FUN_081423e0");
int f_08142420(char *p, int a, int b, int c) __asm__("FUN_08142420");
int f_08142460(char *p, int a, int b, int c) __asm__("FUN_08142460");
int f_081424a0(char *p, int a, int b, int c) __asm__("FUN_081424a0");
int f_08142660(char *p, int a, int b, int c) __asm__("FUN_08142660");
int f_08142680(char *p, int a, int b, int c) __asm__("FUN_08142680");
int f_081426a0(char *p, int a, int b, int c) __asm__("FUN_081426a0");

void thunk_081427a0(char *p) __asm__("FUN_081427a0");
void thunk_081427a0(char *p)
{
    dsp_iface_dtor((DspIfaceObj *)(p - 0x70));
}

#define THUNK(a, t) \
    int thunk_##a(char *p, int x, int y, int z) __asm__("FUN_" #a); \
    int thunk_##a(char *p, int x, int y, int z) { return t(p - 0x70, x, y, z); }

THUNK(081427c0, f_08141660)
THUNK(081427e0, f_08141940)
THUNK(08142800, f_08141a40)
THUNK(08142820, f_081423e0)
THUNK(08142840, f_08142420)
THUNK(08142860, f_08142460)
THUNK(08142880, f_081424a0)
THUNK(081428a0, f_08142660)
THUNK(081428c0, f_08142680)
THUNK(081428e0, f_081426a0)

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

template <class T> hc_Queue<T>::~hc_Queue()
{
    if (buf)
        delete[] buf;
}

struct dsp_ifcmd {
    int type, a, b, c, d;
    dsp_ifcmd()
    {
        a = 0;
        c = 1;
        type = 4;
    }
};

template hc_Queue<dsp_ifcmd>::hc_Queue(unsigned n);
template hc_Queue<dsp_ifcmd>::~hc_Queue();
