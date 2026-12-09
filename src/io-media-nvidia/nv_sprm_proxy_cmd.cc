/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pc_bits {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual unsigned bit();
    virtual unsigned read(int n);
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void skip(int n);
};

struct pc_proxy {
    void *vt;
    void *ovt;
    void *owner;
    pc_bits *cur;

    int nop() throw() __asm__("FUN_08262b60");
    int go(int c) throw(int) __asm__("FUN_08262b80");
    int cmp_go(int a, unsigned op, int c) throw(int) __asm__("FUN_08262dc0");
    int jump(int c) throw(int) __asm__("FUN_08262ee0");
    int cmp_jump(int a, unsigned op, int c) throw(int) __asm__("FUN_08263940");
    int link(int c) throw(int) __asm__("FUN_08263a60");
    int cmp_link(unsigned op, int c) throw(int) __asm__("FUN_08264180");
    int test(int a, int b) throw(int) __asm__("FUN_082642c0");
    int cmp_test(int a, int b, unsigned op) throw(int) __asm__("FUN_082651e0");
    int test_jump(int a, int b, int c) throw(int) __asm__("FUN_08265320");
    int set_op(int a, int b) throw(int) __asm__("FUN_08265420");
    int cmp_set(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265520");
    int set_jump(int a, int b, int c) throw(int) __asm__("FUN_08265680");
    int set_cmp_jump(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265780");
    int cmp_run(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265900");
    int cmp_run_jump(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265b00");
    int exec() throw(int) __asm__("FUN_08262540");
};

int pc_proxy::exec() throw(int)
{
    unsigned ci, si, op, sc, c, so, o, lj;
    switch (cur->read(3)) {
    case 0:
        cur->skip(5);
        ci = cur->bit();
        op = cur->read(3);
        sc = cur->read(4);
        if (op != 0) {
            cur->skip(8);
            return cmp_go(ci, op, sc);
        }
        if (sc != 0) {
            cur->skip(32);
            return go(sc);
        }
        return nop();
    case 1:
        lj = cur->read(1);
        switch (lj) {
        case 0:
            cur->skip(4);
            ci = cur->bit();
            op = cur->read(3);
            c = cur->read(4);
            if (op != 0) {
                cur->skip(8);
                return cmp_jump(ci, op, c);
            }
            cur->skip(32);
            return jump(c);
        case 1: {
            cur->skip(5);
            op = cur->read(3);
            unsigned l = cur->read(4);
            if (op != 0)
                return cmp_link(op, l);
            return link(l);
        }
        default:
            return (int)0x80000044;
        }
    case 2:
        si = cur->bit();
        so = cur->read(4);
        cur->skip(1);
        op = cur->read(3);
        c = cur->read(4);
        if (op != 0)
            return cmp_test(si, so, op);
        if (c != 0)
            return test_jump(si, so, c);
        return test(si, so);
    case 3:
        si = cur->bit();
        o = cur->read(4);
        ci = cur->bit();
        op = cur->read(3);
        c = cur->read(4);
        if (op != 0)
            return cmp_set(si, o, ci, op);
        if (c != 0) {
            cur->skip(12);
            return set_jump(si, o, c);
        }
        cur->skip(12);
        return set_op(si, o);
    case 4:
        si = cur->bit();
        o = cur->read(4);
        ci = cur->bit();
        {
            register unsigned k __asm__ ("r1") = cur->read(3);
            return set_cmp_jump(si, o, ci, k);
        }
    case 5:
        si = cur->bit();
        o = cur->read(4);
        ci = cur->bit();
        {
            register unsigned k __asm__ ("r1") = cur->read(3);
            return cmp_run(si, o, ci, k);
        }
    case 6:
        si = cur->bit();
        o = cur->read(4);
        ci = cur->bit();
        {
            register unsigned k __asm__ ("r1") = cur->read(3);
            return cmp_run_jump(si, o, ci, k);
        }
    default:
        return (int)0x80000044;
    }
    return (int)0x80000044;
}
