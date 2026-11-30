/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI7hc_MemBEC1Ej=FUN_0824d700 -lsda=FUN_0824d700=d_0837ef8a */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc */
void operator delete(void *p) throw();

extern void *const hc_mem_vt[] __asm__("hc_h264dec_memory_vt");
__asm__(".set hc_h264dec_memory_vt, d_082bf5bf + 9");

struct hc_Mem {
    void *const *vt;
};

void hc_mem_dtor(hc_Mem *m) __asm__("hc_h264dec_memory_d1");
void hc_mem_dtor(hc_Mem *m)
{
    m->vt = hc_mem_vt;
}

void hc_mem_ddtor(hc_Mem *m)
{
    m->vt = hc_mem_vt;
    operator delete(m);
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

struct hc_MemB {
    unsigned char b;
};

template hc_Queue<hc_MemB>::hc_Queue(unsigned n);
