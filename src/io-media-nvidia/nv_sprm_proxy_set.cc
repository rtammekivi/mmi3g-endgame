/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pj_bits {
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
    virtual void v14();
    virtual void seek(int pos, int whence);
};

struct ps_proxy {
    void *vt;
    void *ovt;
    void *owner;
    pj_bits *cur;

    unsigned short gprm_op() throw(int) __asm__("FUN_08265ce0");
    unsigned short reg_op() throw(int) __asm__("FUN_08265de0");
    int compare(unsigned op, unsigned short a, unsigned short b) throw() __asm__("FUN_08266100");
    int link(int b) throw(int) __asm__("FUN_08263a60");
    int set_1(int a) throw(int) __asm__("FUN_08264460");
    int set_pair(int a) throw(int) __asm__("FUN_08264b80");
    int set_mode(int a) throw(int) __asm__("FUN_08264d00");
    int set_flags(int a) throw(int) __asm__("FUN_08264ea0");
    int set_audio(int a) throw(int) __asm__("FUN_08265060");
    int cmp_link(unsigned op, int b) throw(int) __asm__("FUN_08264180");
    int set(int a, int op) throw(int) __asm__("FUN_082642c0");
};

int ps_proxy::cmp_link(unsigned op, int b) throw(int)
{
    cur->skip(32);
    unsigned short g = gprm_op();
    unsigned short y = reg_op();
    cur->seek(2, 0);
    if (compare(op, g, y))
        return link(b);
    return 0;
}

int ps_proxy::set(int a, int op) throw(int)
{
    switch (op) {
    case 1:
        return set_1(a);
    case 2:
        return set_pair(a);
    case 3:
        return set_mode(a);
    case 4:
        return set_flags(a);
    case 6:
        return set_audio(a);
    }
    return 0x80000044;
}
