/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pl_bits {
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

struct pl_sprm {
    void set_btn(unsigned n) __asm__("FUN_08260ca0");
};

struct pl_disc;
pl_sprm *pl_sprm_of(pl_disc *d) __asm__("FUN_08205ae0");

struct pl_title {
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
    virtual pl_disc *disc();
};

struct pl_owner {
    virtual void v0();
    virtual void v1();
    virtual pl_title *title();
};

struct pl_nav {
    virtual void v0();
    virtual void v1();
    virtual int top_cell();
    virtual int next_cell();
    virtual int prev_cell();
    virtual int top_pg();
    virtual int next_pg();
    virtual int prev_pg();
    virtual int top_pgc();
    virtual int next_pgc();
    virtual int prev_pgc();
    virtual int up_pgc();
    virtual int tail_pgc();
    virtual int rsm();
    virtual int s14();
    virtual int s15();
    virtual int s16();
    virtual int pgcn(unsigned n);
    virtual int pttn(unsigned n);
    virtual int pgcn15(unsigned n);
    virtual int pttn10(unsigned n);
    virtual int pgn(unsigned n);
    virtual int cn(unsigned n);
};

struct pl_proxy : pl_nav, pl_owner {
    void *owner;
    pl_bits *cur;

    unsigned short gprm(int i) __asm__("FUN_082667a0");
    int jump(int c) throw(int) __asm__("FUN_08262ee0");
};

int pl_proxy::jump(int c) throw(int)
{
    unsigned b;
    unsigned n;
    switch (c) {
    case 1:
        b = cur->read(6);
        cur->skip(2);
        switch (cur->read(8)) {
        case 0:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return 0;
        case 1:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return top_cell();
        case 2:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return next_cell();
        case 3:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return prev_cell();
        case 5:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return top_pg();
        case 6:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return next_pg();
        case 7:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return prev_pg();
        case 9:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return top_pgc();
        case 10:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return next_pgc();
        case 11:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return prev_pgc();
        case 12:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return up_pgc();
        case 13:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return tail_pgc();
        case 16:
            return rsm();
        case 18:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return s15();
        case 19:
            if (b)
                pl_sprm_of(title()->disc())->set_btn(b);
            return s16();
        default:
            return (int)0x80000044;
        }
    case 2:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(3);
        {
            unsigned n = cur->read(7);
            return pgcn(n);
        }
    case 3:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(3);
        {
            unsigned n = cur->read(7);
            return pttn(n);
        }
    case 4:
        cur->skip(1);
        {
            unsigned n = cur->read(15);
            return pgcn15(n);
        }
    case 5:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        {
            unsigned n = cur->read(10);
            return pttn10(n);
        }
    case 6:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(3);
        {
            unsigned n = cur->read(7);
            return pgn(n);
        }
    case 7:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(2);
        n = cur->read(8);
        return cn(n);
    case 10:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(6);
        {
            unsigned n = gprm(cur->read(4)) & 127;
            return pgcn(n);
        }
    case 11:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(6);
        {
            unsigned n = gprm(cur->read(4)) & 127;
            return pttn(n);
        }
    case 12:
        cur->skip(12);
        {
            unsigned n = gprm(cur->read(4)) & 0x7fff;
            return pgcn15(n);
        }
    case 14:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(6);
        {
            unsigned n = gprm(cur->read(4)) & 127;
            return pgn(n);
        }
    case 15:
        b = cur->read(6);
        if (b)
            pl_sprm_of(title()->disc())->set_btn(b);
        cur->skip(6);
        n = gprm(cur->read(4)) & 0xff;
        return cn(n);
    }
    return (int)0x80000044;
}
