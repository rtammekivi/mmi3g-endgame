/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueIP9cbref_bufEC1EP12hc_QListenerj=FUN_081076a0,_ZN8hc_QueueIP9cbref_bufED1Ev=FUN_08107800 -lsda=FUN_081076a0=d_0837c1a8,FUN_08107800=d_0837c1b2 */
/* asmtree-syms: _ZdlPv=0x08045420 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
void operator delete(void *p) throw();

struct CBuffers {
    void *vt;
};

extern char cbuffers_reference_vt __asm__("d_082b0ae0");

void cbuffers_dtor(CBuffers *p) __asm__("FUN_08105f40");

void cbuffers_reference_dtor(CBuffers *p) __asm__("FUN_08107640");
void cbuffers_reference_dtor(CBuffers *p)
{
    p->vt = &cbuffers_reference_vt;
    cbuffers_dtor(p);
    __asm__ __volatile__("");
}

void cbuffers_reference_ddtor(CBuffers *p) __asm__("FUN_08107660");
void cbuffers_reference_ddtor(CBuffers *p)
{
    p->vt = &cbuffers_reference_vt;
    cbuffers_dtor(p);
    operator delete(p);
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
struct cbref_buf;

template hc_Queue<cbref_buf *>::hc_Queue(hc_QListener *l, unsigned n);
template hc_Queue<cbref_buf *>::~hc_Queue();
