/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct hc_Event {
    int d[2];
    hc_Event(int manual, int state);
    ~hc_Event();
    int Wait(int timeout);
};

struct NvDspHealthMonitorTask {
    int cmd;
    hc_Event *done;
    int *result;
    int x12;
    int arg;
};

template <class T> struct hc_Queue {
    T *buf;
    int d[11];
    int Put(const T *v, int timeout);
};

struct CNvThread {
    virtual ~CNvThread();
    virtual void Run(int arg);
    virtual void Join();
    virtual void Wake();
    int d[15];
};

struct CNvDspHealthMonitorThread : CNvThread {
    hc_Queue<NvDspHealthMonitorTask> queue;
    int Send(NvDspHealthMonitorTask *t);
};

__asm__(".set _ZN8hc_EventC1Eii, FUN_081658c0");
__asm__(".set _ZN8hc_EventD1Ev, FUN_081659a0");
__asm__(".set _ZN8hc_Event4WaitEi, FUN_08165a00");
__asm__(".set _ZN8hc_QueueI22NvDspHealthMonitorTaskE3PutEPKS0_i, FUN_08142c20");
__asm__(".global FUN_08142520\n.set FUN_08142520, _ZN25CNvDspHealthMonitorThread4SendEP22NvDspHealthMonitorTask");

int CNvDspHealthMonitorThread::Send(NvDspHealthMonitorTask *t)
{
    hc_Event done(0, 0);
    int result;
    result = 0;
    t->done = &done;
    t->result = &result;
    if (queue.Put(t, -1))
        Wake();
    done.Wait(-1);
    return result;
}
