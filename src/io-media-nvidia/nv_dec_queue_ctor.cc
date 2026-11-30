/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN8gh_QueueI6gh_E16EC1Ej=FUN_081fbaa0,_ZN8gh_QueueI6gh_E16ED1Ev=FUN_081fbc40,_ZN8gh_QueueI5gh_E8EC1Ej=FUN_081fbd80,_ZN8gh_QueueI5gh_E8ED1Ev=FUN_081fbf20,_ZN8gh_QueueI6gh_E40EC1Ej=FUN_081fc060,_ZN8gh_QueueI6gh_E40ED1Ev=FUN_081fc200,_ZN8gh_QueueI6gh_E90EC1Ej=FUN_081fc340,_ZN8gh_QueueI6gh_E90ED1Ev=FUN_081fc560,_ZN8gh_QueueI6gh_P04ED1Ev=FUN_081fc6e0,_ZN8gh_QueueI6gh_P08ED1Ev=FUN_081fc820 */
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

struct gh_E8 {
    int d[2];
    gh_E8();
};
__asm__(".set _ZN5gh_E8C1Ev, FUN_0820c560");

struct gh_E40 {
    int d[10];
    gh_E40();
};
__asm__(".set _ZN6gh_E40C1Ev, FUN_08206a40");

struct gh_E90 {
    int d[36];
    gh_E90();
    ~gh_E90();
};
__asm__(".set _ZN6gh_E90C1Ev, FUN_081f1e40");
__asm__(".set _ZN6gh_E90D1Ev, FUN_081f1fa0");

struct gh_P04 {
    int d;
};

struct gh_P08 {
    int d[2];
};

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
template <class T> void _dq_kill(gh_Queue<T> *q) { q->~gh_Queue(); }
template void _dq_root<gh_E16>(void *p, unsigned n);
template void _dq_kill<gh_E16>(gh_Queue<gh_E16> *q);
template void _dq_root<gh_E8>(void *p, unsigned n);
template void _dq_kill<gh_E8>(gh_Queue<gh_E8> *q);
template void _dq_root<gh_E40>(void *p, unsigned n);
template void _dq_kill<gh_E40>(gh_Queue<gh_E40> *q);
template void _dq_root<gh_E90>(void *p, unsigned n);
template void _dq_kill<gh_E90>(gh_Queue<gh_E90> *q);
template void _dq_kill<gh_P04>(gh_Queue<gh_P04> *q);
template void _dq_kill<gh_P08>(gh_Queue<gh_P08> *q);
