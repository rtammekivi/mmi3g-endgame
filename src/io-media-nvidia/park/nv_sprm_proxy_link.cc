/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pk_bits {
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

struct pk_sprm {
    void reset() __asm__("FUN_08261360");
};

struct pk_disc;
pk_sprm *pk_sprm_of(pk_disc *d) __asm__("FUN_08205ae0");
int pk_disc_pos(pk_disc *d) __asm__("FUN_08205e00");
int pk_disc_ok(pk_disc *d) __asm__("FUN_08206040");

struct pk_dom;
int pk_set_dom(pk_dom *d) __asm__("FUN_082118c0");

struct pk_title {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual pk_dom *dom();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual pk_disc *disc();
};

struct pk_owner {
    virtual void v0();
    virtual void v1();
    virtual pk_title *title();
};

struct pk_nav {
    virtual void v0();
    virtual void v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int v8();
    virtual int v9();
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17(unsigned n);
    virtual int v18(unsigned n);
    virtual int v19(unsigned n);
    virtual int v20(unsigned n);
    virtual int v21(unsigned n);
    virtual int v22(unsigned n);
    virtual int v23(unsigned n, unsigned m);
    virtual int v24(unsigned n, unsigned m);
    virtual int v25();
    virtual int v26(unsigned n);
    virtual int v27(unsigned a, unsigned b, unsigned c);
    virtual int v28(unsigned n);
    virtual int v29(unsigned n, unsigned m);
    virtual int v30(unsigned n, unsigned m);
    virtual int v31(unsigned n, unsigned m);
};

struct pk_proxy : pk_nav, pk_owner {
    void *owner;
    pk_bits *cur;

    int link(int c) throw(int) __asm__("FUN_08263a60");
};

int pk_proxy::link(int c) throw(int)
{
    unsigned a, s, y, x, p, q, n;
    switch (c) {
    case 1:
        pk_set_dom(title()->dom());
        return v14();
    case 2:
        pk_set_dom(title()->dom());
        pk_sprm_of(title()->disc())->reset();
        cur->skip(25);
        return v23(cur->read(7), 1);
    case 3:
        pk_set_dom(title()->dom());
        pk_sprm_of(title()->disc())->reset();
        cur->skip(25);
        return v24(cur->read(7), 1);
    case 5:
        pk_set_dom(title()->dom());
        pk_sprm_of(title()->disc())->reset();
        cur->skip(6);
        a = cur->read(10);
        cur->skip(9);
        return v24(cur->read(7), a);
    case 6:
        cur->skip(24);
        s = cur->read(2);
        cur->seek(2, 0);
        switch (s) {
        case 0:
            return v25();
        case 1:
            return v26(0);
        case 2:
            cur->skip(9);
            p = cur->read(7);
            cur->skip(1);
            q = cur->read(7);
            { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
            cur->skip(4);
            { unsigned r = cur->read(4); return v27(q, p, r); }
        case 3:
            cur->skip(1);
            x = cur->read(15);
            return v26(x);
        default:
            return (int)0x80000044;
        }
    case 8:
        if (pk_disc_pos(title()->disc()) == 7)
            { return 0; }
        cur->skip(1);
        x = cur->read(15);
        y = cur->read(8);
        s = cur->read(2);
        cur->skip(2);
        {
            unsigned z = cur->read(4);
            switch (s) {
            case 0:
                return v28(y);
            case 1:
                return v29(0, y);
            case 2:
                return v30(z, y);
            case 3:
                return v29(x, y);
            default:
                return (int)0x80000044;
            }
        }
    case 9:
        pk_set_dom(title()->dom());
        cur->skip(28);
        n = cur->read(4);
        return v31(n, 1);
    case 11:
        if (pk_disc_ok(title()->disc()) == 0)
            { return 0; }
        return v13();
    case 10:
        pk_set_dom(title()->dom());
        cur->skip(12);
        n = cur->read(4);
        cur->skip(9);
        { unsigned m = cur->read(7); return v31(n, m); }
    }
    { register int z__ __asm__("r1"); __asm__ volatile ("" : "=z" (z__)); }
    return (int)0x80000044;
}
