/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct po_bits {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual unsigned read(int n);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void skip(int n);
};

struct po_proxy {
    void *vt;
    void *ovt;
    void *owner;
    po_bits *cur;

    unsigned short gprm(int i) __asm__("FUN_082667a0");
    unsigned short gprm_op() throw(int) __asm__("FUN_08265ce0");
};

unsigned short po_proxy::gprm_op() throw(int)
{
    cur->skip(4);
    return gprm(cur->read(4));
}
