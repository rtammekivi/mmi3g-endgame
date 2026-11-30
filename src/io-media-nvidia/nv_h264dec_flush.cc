/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct CNvEvent {
    CNvEvent(int manual, int state);
    ~CNvEvent();
    unsigned Handle();
    int Wait(int timeout);
    int d[2];
};
__asm__(".set _ZN8CNvEventC1Eii, FUN_081658c0");
__asm__(".set _ZN8CNvEventD1Ev, FUN_081659a0");
__asm__(".set _ZN8CNvEvent6HandleEv, FUN_08165b40");
__asm__(".set _ZN8CNvEvent4WaitEi, FUN_08165a00");

struct HdMsg {
    int type;
    unsigned done;
    void *buf;
    int len;
};

struct FrameQueue {
    int d[13];
};

int fq_put(FrameQueue *q, const HdMsg *v, int timeout) __asm__("FUN_0812b2a0");

struct HdThread {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Wake();
    int pad[15];
};

struct H264Dec {
    void *vt;
    HdThread thread;
    void *iface;
    void *owner;
    void *dec;
    int event[2];
    void *freeq;
    FrameQueue msgq;
    int params[10];
    int busy;
    int flushing;
    int Flush() __asm__("FUN_0812ab80");
};

int H264Dec::Flush()
{
    CNvEvent ev(0, 0);
    HdMsg m;
    m.type = 2;
    m.done = ev.Handle();
    fq_put(&msgq, &m, -1);
    HdThread *t = &thread;
    t->Wake();
    ev.Wait(-1);
    busy = 0;
    return 0;
}
