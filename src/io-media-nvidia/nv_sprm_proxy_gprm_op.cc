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

struct po_sprm {
    unsigned short get(int i) __asm__("FUN_082607e0");
};

struct po_gprm {
    unsigned short get(int i) __asm__("FUN_08266fe0");
};

struct po_disc;
po_sprm *po_sprm_of(po_disc *d) __asm__("FUN_08205ae0");
po_gprm *po_gprm_of(po_disc *d) __asm__("FUN_08205b20");

struct po_title {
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
    virtual po_disc *disc();
};

struct po_owner {
    virtual void v0();
    virtual void v1();
    virtual po_title *title();
};

struct po_ix {
    virtual void f0();
};

struct po_proxy : po_ix, po_owner {
    void *owner;
    po_bits *cur;

    unsigned short gprm(int i) __asm__("FUN_082667a0");
    unsigned short gprm_op() throw(int) __asm__("FUN_08265ce0");
    unsigned short reg_op() throw(int) __asm__("FUN_08265de0");
    unsigned short operand(int c) throw(int) __asm__("FUN_08265f60");
};

unsigned short po_proxy::gprm_op() throw(int)
{
    cur->skip(4);
    return gprm(cur->read(4));
}

unsigned short po_proxy::reg_op() throw(int)
{
    unsigned n;
    bool sprm = cur->read(1);
    cur->skip(2);
    n = cur->read(5);
    if (sprm)
        return po_sprm_of(title()->disc())->get(n);
    return po_gprm_of(title()->disc())->get(n);
}

unsigned short po_proxy::operand(int c) throw(int)
{
    if (c)
        return cur->read(16);
    cur->skip(8);
    unsigned n;
    bool sprm = cur->read(1);
    cur->skip(2);
    n = cur->read(5);
    if (sprm)
        return po_sprm_of(title()->disc())->get(n);
    return po_gprm_of(title()->disc())->get(n);
}
