/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI7gm_qcmdEC1Ej=FUN_0820bd80,_ZN8hc_QueueI6gm_qevEC1Ej=FUN_0820bee0 -lsda=FUN_0820bd80=d_0837e4e8,FUN_0820bee0=d_0837e4fa */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */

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

struct gm_qcmd {
    int d[10];
};

struct gm_qev {
    int d[10];
};

template hc_Queue<gm_qcmd>::hc_Queue(unsigned n);
template hc_Queue<gm_qev>::hc_Queue(unsigned n);
