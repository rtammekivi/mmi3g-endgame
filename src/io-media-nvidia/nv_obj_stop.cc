/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__(".set _ZN8DspMixer4stopEv, FUN_08144d40");

struct nv_closer {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int lock(int h, int mode);
};

struct nv_guard {
    nv_closer *owner;
    int mode;
    int h;
    nv_guard(nv_closer *o, int hh) : owner(o), mode(9), h(hh)
    {
        if (owner && h != -1)
            owner->lock(h, 1);
    }
    ~nv_guard()
    {
        if (owner && h != -1)
            owner->lock(h, mode);
    }
};

struct DspMixer {
    ~DspMixer();
    void stop();
};

struct nv_handle {
    char pad[52];
    nv_closer *owner;
    int h;
};

struct nv_obj {
    void *vptr;
    int x4;
    DspMixer *x8;
    char pad[52];
    nv_handle m;
    int stop() __asm__("FUN_080a3f20");
};

int nv_obj::stop()
{
    nv_guard g(m.owner, m.h);

    if (x8)
        x8->stop();
    delete x8;
    x8 = 0;
    x4 = 0;
    return 0;
}
