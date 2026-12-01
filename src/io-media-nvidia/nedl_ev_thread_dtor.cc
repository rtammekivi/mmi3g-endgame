/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN14nedl_ev_threadD1Ev=FUN_080a2e60,_ZN14nedl_ev_threadD0Ev=FUN_080a2f20 -lsda=FUN_080a2e60=d_0837a9fe,FUN_080a2f20=d_0837aa04 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZN9hc_ThreadD2Ev=0x08167780 */
inline void *operator new(unsigned, void *p) throw() { return p; }

struct hc_Thread {
    hc_Thread();
    virtual ~hc_Thread();
    int pad[15];
};
__asm__(".set _ZN9hc_ThreadD2Ev, FUN_08167780");
__asm__(".set _ZTV14nedl_ev_thread, 0x082a5b4c");
__asm__(".set _ZN8hc_QueueI8nedl_qevED1Ev, FUN_080a1c40");
struct nedl_qev {
    int d[2];
};
struct hc_QListener;

template <class T> struct hc_Queue {
    T *buf;
    int mutex[2];
    int free_sem[2];
    int used_sem[2];
    unsigned size;
    unsigned count;
    unsigned rd;
    unsigned wr;
    hc_QListener *listener;
    hc_Queue(unsigned n);
    ~hc_Queue();
};

struct nedl_ev_thread : hc_Thread {
    hc_Queue<nedl_qev> queue;
    nedl_ev_thread() : queue(16) {}
};

template <class T> void _mq_new(void *p) { new (p) T(); }
template void _mq_new<nedl_ev_thread>(void *p);
