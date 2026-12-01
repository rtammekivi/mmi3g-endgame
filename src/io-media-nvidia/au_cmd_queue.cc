/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8CNvQueueI8AuCmdMsgEC1Ej=FUN_080b4720,_ZN8CNvQueueI8AuCmdMsgED1Ev=FUN_080b4880 -lsda=FUN_080b4720=d_0837adbc,FUN_080b4880=d_0837adc6 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znaj=0x08044fdc _ZdaPv=0x08045984 */

struct CNvMutex {
    int d[2];
    CNvMutex();
    ~CNvMutex();
};
__asm__(".set _ZN8CNvMutexC1Ev, FUN_08165320");
__asm__(".set _ZN8CNvMutexD1Ev, FUN_08165400");

struct CNvSemaphore {
    int d[2];
    CNvSemaphore(unsigned init, unsigned max);
    ~CNvSemaphore();
};
__asm__(".set _ZN12CNvSemaphoreC1Ejj, FUN_08165c00");
__asm__(".set _ZN12CNvSemaphoreD1Ev, FUN_08165d00");

struct CNvQueueListener;

template <class T> struct CNvQueue {
    T *buf;
    CNvMutex mutex;
    CNvSemaphore free_sem;
    CNvSemaphore used_sem;
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    CNvQueueListener *listener;
    CNvQueue(unsigned n);
    ~CNvQueue();
};

template <class T> CNvQueue<T>::CNvQueue(unsigned n)
    : free_sem(n, n), used_sem(0, n)
{
    size = n;
    count = 0;
    rd = 0;
    wr = 0;
    listener = 0;
    buf = new T[n];
}

template <class T> CNvQueue<T>::~CNvQueue()
{
    if (buf)
        delete[] buf;
}

struct AuCmdMsg {
    int w[8];
};

inline void *operator new(unsigned, void *p, int) { return p; }

template <int N> void mk(void *p, unsigned n)
{
    new (p, 0) CNvQueue<AuCmdMsg>(n);
}

template <int N> void rm(CNvQueue<AuCmdMsg> *q)
{
    q->~CNvQueue();
}

template void mk<0>(void *p, unsigned n);
template void rm<0>(CNvQueue<AuCmdMsg> *q);
