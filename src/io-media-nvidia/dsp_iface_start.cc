/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
struct DspIface {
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
    virtual void v17();
    virtual void v18();
    virtual void start();
    virtual void stop();
    char pad[176];
    int ready;
    int pad2;
    int mode;
};

int dsp_iface_start(DspIface *d, int mode) __asm__("FUN_08142660");
int dsp_iface_start(DspIface *d, int mode)
{
    d->mode = mode;
    d->start();
    return 0;
}
