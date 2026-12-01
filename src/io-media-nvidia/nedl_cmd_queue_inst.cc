/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8hc_QueueIP9nedl_qcmdEC1Ej=FUN_080a16e0,_ZN8hc_QueueIP9nedl_qcmdED1Ev=FUN_080a1840,_ZN8hc_QueueI9nedl_qmsgEC1Ej=FUN_080a1980,_ZN8hc_QueueI9nedl_qmsgED1Ev=FUN_080a1b00,_ZN8hc_QueueI8nedl_qevED1Ev=FUN_080a1c40 -lsda=FUN_080a16e0=d_0837a9b0,FUN_080a1840=d_0837a9ba,FUN_080a1980=d_0837a9c2,FUN_080a1b00=d_0837a9cc,FUN_080a1c40=d_0837a9d4 */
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
struct nedl_qcmd;
struct nedl_qmsg {
    int x0;
    int pad[18];
    int x76;
    int x80;
    nedl_qmsg() : x0(0), x76(0), x80(0) {}
};
struct nedl_qev {
    int d[2];
};

template hc_Queue<nedl_qcmd *>::hc_Queue(unsigned n);
template hc_Queue<nedl_qcmd *>::~hc_Queue();
template hc_Queue<nedl_qmsg>::hc_Queue(unsigned n);
template hc_Queue<nedl_qmsg>::~hc_Queue();
template hc_Queue<nedl_qev>::~hc_Queue();
