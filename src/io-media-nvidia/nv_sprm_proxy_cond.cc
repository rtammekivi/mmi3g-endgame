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

struct pj_flags {
    int b10;
    int b11;
    int b12;
    int b2;
    int b3;
    int b4;
};

struct pj_sprm {
    void set_pair(unsigned short v, unsigned short n) __asm__("FUN_08260d20");
    void set_flags(const pj_flags *f) __asm__("FUN_08260d80");
    void set_audio(unsigned n) __asm__("FUN_08260ca0");
};

struct pj_gprm {
    void set_mode(unsigned short i, unsigned m, unsigned short v) __asm__("FUN_08267080");
};

struct pj_disc;
pj_sprm *pj_sprm_of(pj_disc *d) __asm__("FUN_08205ae0");
pj_gprm *pj_gprm_of(pj_disc *d) __asm__("FUN_08205b20");

struct pj_title {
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
    virtual pj_disc *disc();
};

struct pj_owner {
    virtual void v0();
    virtual void v1();
    virtual pj_title *title();
};

struct pj_ix {
    virtual void f0();
};

struct pj_proxy : pj_ix, pj_owner {
    void *owner;
    pj_bits *cur;

    int test(int a, int b) throw(int) __asm__("FUN_082642c0");
    int jump(int c) throw(int) __asm__("FUN_08262ee0");
    int set_pair(int a) throw(int) __asm__("FUN_08264b80");
    int set_mode(int a) throw(int) __asm__("FUN_08264d00");
    int set_flags(int a) throw(int) __asm__("FUN_08264ea0");
    int set_audio(int a) throw(int) __asm__("FUN_08265060");
    int cmp_test(int a, int b, unsigned op) throw(int) __asm__("FUN_082651e0");
    int test_jump(int a, int b, int c) throw(int) __asm__("FUN_08265320");
    int exec(int a, int b, int c, unsigned short w) __asm__("FUN_08266200");
    int set_op(int a, int b) throw(int) __asm__("FUN_08265420");
    unsigned short gprm_op() throw(int) __asm__("FUN_08265ce0");
    unsigned short operand(int c) throw(int) __asm__("FUN_08265f60");
    int compare(unsigned op, unsigned short a, unsigned short b) throw() __asm__("FUN_08266100");
    int cmp_set(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265520");
    int set_jump(int a, int b, int c) throw(int) __asm__("FUN_08265680");
    unsigned short gprm(int i) __asm__("FUN_082667a0");
    unsigned short reg_op() throw(int) __asm__("FUN_08265de0");
    int run(int a, int b, int c, unsigned short w, int imm, int r) __asm__("FUN_08266240");
    int cmp_run(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265900");
    int cmp_run_jump(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265b00");
    int set_cmp_jump(int a, int b, int c, unsigned op) throw(int) __asm__("FUN_08265780");
};

int pj_proxy::set_pair(int a) throw(int)
{
    unsigned short v;
    unsigned short n;
    if (a) {
        v = cur->read(16);
        cur->skip(1);
        n = cur->read(15);
    } else {
        cur->skip(12);
        v = gprm(cur->read(4));
        cur->skip(1);
        n = cur->read(15);
    }
    pj_sprm_of(title()->disc())->set_pair(v, n);
    return 0;
}

int pj_proxy::set_mode(int a) throw(int)
{
    unsigned short i;
    unsigned m;
    unsigned short v;
    if (a)
        v = cur->read(16);
    else {
        cur->skip(12);
        v = gprm(cur->read(4));
    }
    cur->skip(8);
    m = cur->read(1);
    cur->skip(3);
    i = cur->read(4);
    pj_gprm_of(title()->disc())->set_mode(i, m, v);
    return 0;
}

int pj_proxy::set_flags(int a) throw(int)
{
    pj_flags f;
    unsigned short w;
    if (a) {
        cur->skip(16);
        w = cur->read(16);
    } else {
        cur->skip(28);
        w = gprm(cur->read(4));
    }
    f.b10 = w >> 10 & 1;
    f.b11 = w >> 11 & 1;
    f.b12 = w >> 12 & 1;
    f.b2 = w >> 2 & 1;
    f.b3 = w >> 3 & 1;
    f.b4 = w >> 4 & 1;
    pj_sprm_of(title()->disc())->set_flags(&f);
    return 0;
}

int pj_proxy::set_audio(int a) throw(int)
{
    unsigned v;
    if (a) {
        cur->skip(16);
        v = cur->read(6);
        cur->skip(10);
    } else {
        cur->skip(28);
        v = gprm(cur->read(4)) >> 10 & 63;
    }
    pj_sprm_of(title()->disc())->set_audio(v);
    return 0;
}

int pj_proxy::cmp_test(int a, int b, unsigned op) throw(int)
{
    cur->skip(32);
    unsigned short g = gprm_op();
    unsigned short y = reg_op();
    cur->seek(2, 0);
    if (compare(op, g, y))
        return test(a, b);
    return 0;
}

int pj_proxy::test_jump(int a, int b, int c) throw(int)
{
    int r = test(a, b);
    if (r != 0)
        return r;
    return jump(c);
}

int pj_proxy::set_op(int a, int b) throw(int)
{
    unsigned x = cur->read(4);
    unsigned short w = cur->read(16);
    int r = exec(b, x, a, w);
    return r;
}

int pj_proxy::cmp_set(int a, int b, int c, unsigned op) throw(int)
{
    unsigned short x = gprm_op();
    cur->skip(24);
    unsigned short y = operand(c);
    cur->seek(2, 0);
    cur->skip(12);
    if (compare(op, x, y))
        return set_op(a, b);
    return 0;
}

int pj_proxy::set_jump(int a, int b, int c) throw(int)
{
    int r = set_op(a, b);
    if (r != 0)
        return r;
    return jump(c);
}

int pj_proxy::set_cmp_jump(int a, int b, int c, unsigned op) throw(int)
{
    unsigned x = cur->read(4);
    unsigned short w = cur->read(16);
    int r = exec(b, x, a, w);
    if (r != 0)
        return r;
    unsigned short g = gprm(x);
    unsigned short y = operand(c);
    if (compare(op, g, y))
        return jump(1);
    return 0;
}

int pj_proxy::cmp_run(int a, int b, int c, unsigned op) throw(int)
{
    unsigned x = cur->read(4);
    unsigned short w;
    bool imm;
    unsigned r;
    unsigned short g;
    unsigned short y;
    if (a) {
        w = cur->read(16);
        imm = false;
        r = 0;
        g = gprm_op();
        y = reg_op();
    } else {
        w = 0;
        imm = cur->read(1);
        cur->skip(2);
        r = cur->read(5);
        g = gprm_op();
        y = operand(c);
    }
    if (!compare(op, g, y))
        return 0;
    int n = run(b, x, a, w, imm, r);
    if (n != 0)
        return n;
    return jump(1);
}

int pj_proxy::cmp_run_jump(int a, int b, int c, unsigned op) throw(int)
{
    unsigned x = cur->read(4);
    unsigned short w;
    bool imm;
    unsigned r;
    unsigned short g;
    unsigned short y;
    if (a) {
        w = cur->read(16);
        imm = false;
        r = 0;
        g = gprm_op();
        y = reg_op();
    } else {
        w = 0;
        imm = cur->read(1);
        cur->skip(2);
        r = cur->read(5);
        g = gprm_op();
        y = operand(c);
    }
    if (compare(op, g, y)) {
        int n = run(b, x, a, w, imm, r);
        if (n != 0)
            return n;
    }
    return jump(1);
}
