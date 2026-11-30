/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV7gx_Base = 0x082ba48c");
__asm__("_ZTV6gx_Bsp = 0x082bafac");

struct gx_dev {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void release();
};

struct gx_out {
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
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void close();
};

struct gx_sub {
    char pad0[16];
    gx_dev *dev;
    char pad20[0x330 - 20];
    gx_out *out;
    void fini()
    {
        if (dev)
            dev->release();
        dev = 0;
        if (out)
            out->close();
    }
};

struct gx_Base {
    virtual void b0();
    virtual ~gx_Base() {}
};

struct gx_Bsp : gx_Base {
    char bits[12];
    gx_sub c;
    virtual void k0();
    virtual ~gx_Bsp();
    void close() __asm__("FUN_081db9e0");
};

gx_Bsp::~gx_Bsp()
{
    close();
    c.fini();
    c.out = 0;
}

__asm__(".global FUN_081db540\n.set FUN_081db540, _ZN6gx_BspD2Ev\n"
        ".global FUN_081db640\n.set FUN_081db640, _ZN6gx_BspD1Ev\n"
        ".global FUN_081db740\n.set FUN_081db740, _ZN6gx_BspD0Ev");
