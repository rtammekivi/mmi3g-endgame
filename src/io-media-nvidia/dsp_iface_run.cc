/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct nv_lock {
    int d[2];
    nv_lock(void *m);
    ~nv_lock();
};
__asm__(".set _ZN7nv_lockC1EPv, FUN_08165640");
__asm__(".set _ZN7nv_lockD1Ev, FUN_08165740");

struct CNvThread {
    virtual ~CNvThread();
    virtual void Run(int arg);
    virtual void Join();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual int IsSelf();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    char t[60];
};

struct DspIface : CNvThread {
    ~DspIface();
    virtual int Start();
    virtual int Stop();
    char pad[104];
    char lock[8];
    int running;
    int started;
};

int dsp_iface_cmd4(DspIface *d) __asm__("FUN_081424e0");

__asm__(".global FUN_08141940\n.set FUN_08141940, _ZN8DspIface5StartEv");
__asm__(".global FUN_08141a40\n.set FUN_08141a40, _ZN8DspIface4StopEv");

int DspIface::Start()
{
    nv_lock l(lock);
    if (!running) {
        Run(0);
        running = 1;
        started = 1;
    }
    return 0;
}

int DspIface::Stop()
{
    nv_lock l(lock);
    if (running) {
        if (IsSelf() == 0) {
            dsp_iface_cmd4(this);
            Join();
        }
        running = 0;
    }
    return 0;
}
