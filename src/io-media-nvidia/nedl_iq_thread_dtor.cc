/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN14nedl_iq_threadD1Ev=FUN_080a3240,_ZN14nedl_iq_threadD0Ev=FUN_080a3300 -lsda=FUN_080a3240=d_0837aa0a,FUN_080a3300=d_0837aa10 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZN9hc_ThreadD2Ev=0x08167780 */
inline void *operator new(unsigned, void *p) throw() { return p; }

struct hc_Thread {
    hc_Thread();
    virtual ~hc_Thread();
    int pad[15];
};
__asm__(".set _ZN9hc_ThreadD2Ev, FUN_08167780");
__asm__(".set _ZTV14nedl_iq_thread, 0x082a5b90");
__asm__(".set _ZN8hc_QueueIPvED1Ev, FUN_080a2220");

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

struct nedl_iq_thread : hc_Thread {
    hc_Queue<void *> queue;
    nedl_iq_thread() : queue(16) {}
};

template <class T> void _mq_new(void *p) { new (p) T(); }
template void _mq_new<nedl_iq_thread>(void *p);
