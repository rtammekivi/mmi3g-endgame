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

struct NvSrcCmd {
    int cmd;
    int x4;
    int *result;
    unsigned done;
};

struct NvCmdQueue {
    int x[12];
};

int fq_put(NvCmdQueue *q, const NvSrcCmd *v, int timeout) __asm__("FUN_080f7e20");

struct NvCmdSrc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual int Wake();
    char pad4[0x44];
    float speed;
    int state;
    NvCmdQueue queue;
};

int nv_src_send(NvCmdSrc *s, NvSrcCmd *c) __asm__("FUN_080f7860");
int nv_src_send(NvCmdSrc *s, NvSrcCmd *c)
{
    int result = 0x8000000b;
    CNvEvent ev(0, 0);
    c->result = &result;
    c->done = ev.Handle();
    fq_put(&s->queue, c, -1);
    s->Wake();
    ev.Wait(-1);
    return result;
}
