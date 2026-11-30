/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI7src_cmdEC1Ej=FUN_080f7b80,_ZN8hc_QueueI7src_cmdED1Ev=FUN_080f7ce0 -lsda=FUN_080f7b80=d_0837bec8,FUN_080f7ce0=d_0837bed2 */
/* asmtree-syms: _ZdaPv=0x08045984 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc */
struct nv_trace {
    int x0;
    int x4;
    int level;
    int size;
    char *buf;
};

extern nv_trace nv_trace_obj __asm__("d_083807ac");
extern char nv_mutex_obj __asm__("d_08380ee0");

extern "C" void _ZdaPv(void *p);
void nv_mutex_destroy(void *m) __asm__("FUN_08165400");

void nv_src_cmd_trace_tcf(void) __asm__("FUN_080f7a60");
void nv_src_cmd_trace_tcf(void)
{
    if (nv_trace_obj.buf)
        _ZdaPv(nv_trace_obj.buf);
}

void nv_src_cmd_mutex_tcf(void) __asm__("FUN_080f7aa0");
void nv_src_cmd_mutex_tcf(void)
{
    nv_mutex_destroy(&nv_mutex_obj);
}

int nv_src_f71c0(char *p) __asm__("FUN_080f71c0");
int nv_src_f73a0(char *p) __asm__("FUN_080f73a0");
int nv_src_f7720(char *p) __asm__("FUN_080f7720");
int nv_src_process(char *p) __asm__("FUN_080f77c0");

int t_080f7ac0(char *p) __asm__("FUN_080f7ac0");
int t_080f7ac0(char *p)
{
    return nv_src_f71c0(p + *(int *)(*(char **)p - 20));
}

int t_080f7ae0(char *p) __asm__("FUN_080f7ae0");
int t_080f7ae0(char *p)
{
    return nv_src_f71c0(p - 8);
}

int t_080f7b00(char *p) __asm__("FUN_080f7b00");
int t_080f7b00(char *p)
{
    return nv_src_f73a0(p + *(int *)(*(char **)p - 20));
}

int t_080f7b20(char *p) __asm__("FUN_080f7b20");
int t_080f7b20(char *p)
{
    return nv_src_f73a0(p - 8);
}

int t_080f7b40(char *p) __asm__("FUN_080f7b40");
int t_080f7b40(char *p)
{
    return nv_src_f7720(p - 8);
}

int t_080f7b60(char *p) __asm__("FUN_080f7b60");
int t_080f7b60(char *p)
{
    return nv_src_process(p - 8);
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
struct src_cmd {
    int d[4];
};

template hc_Queue<src_cmd>::hc_Queue(unsigned n);
template hc_Queue<src_cmd>::~hc_Queue();
