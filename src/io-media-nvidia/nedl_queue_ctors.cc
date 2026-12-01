/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueI10nedl_qmsg2EC1Ej=FUN_080a2600,_ZN8hc_QueueI9nedl_qreqEC1Ej=FUN_080a2780 -lsda=FUN_080a2600=d_0837a9e4,FUN_080a2780=d_0837a9ee */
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


struct nedl_qmsg2 {
    int x0;
    int pad[18];
    int x76;
    int x80;
    nedl_qmsg2() : x0(0), x76(0), x80(0) {}
};
struct nedl_qreq {
    int x0;
    int x4;
    int pad[5];
    int x28;
    int x32;
    int x36;
    nedl_qreq() { x0 = 2; x28 = 0; x32 = 0; x4 = 0; }
};

template hc_Queue<nedl_qmsg2>::hc_Queue(unsigned n);
template hc_Queue<nedl_qreq>::hc_Queue(unsigned n);
