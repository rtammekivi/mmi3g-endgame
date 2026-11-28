/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN8gh_QueueI6gh_E16EC1Ej=FUN_081fbaa0 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */
inline void *operator new(unsigned, void *p) throw() { return p; }

struct gh_Mutex {
    int d[2];
    gh_Mutex();
    ~gh_Mutex();
};
__asm__(".set _ZN8gh_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8gh_MutexD1Ev, FUN_08165400");

struct gh_Sem {
    int d[2];
    gh_Sem(unsigned init, unsigned max);
    ~gh_Sem();
};
__asm__(".set _ZN6gh_SemC1Ejj, FUN_08165c00");
__asm__(".set _ZN6gh_SemD1Ev, FUN_08165d00");

struct gh_E16 {
    int d[4];
    gh_E16();
};
__asm__(".set _ZN6gh_E16C1Ev, FUN_08261860");

struct gh_QListener;

template <class T> struct gh_Queue {
    T *buf;
    gh_Mutex mutex;
    gh_Sem free_sem;
    gh_Sem used_sem;
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    gh_QListener *listener;
    gh_Queue(unsigned n);
    ~gh_Queue();
};

template <class T> gh_Queue<T>::gh_Queue(unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = 0;
    buf = new T[n];
}

template <class T> gh_Queue<T>::~gh_Queue()
{
    if (buf)
        delete[] buf;
}

template <class T> void _dq_root(void *p, unsigned n) { new (p) gh_Queue<T>(n); }
template void _dq_root<gh_E16>(void *p, unsigned n);
