/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pg_bits {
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

struct pg_sprm {
    int angle() __asm__("FUN_08260e60");
    void set_angle(int n) __asm__("FUN_08260e40");
};

struct pg_disc;
pg_sprm *pg_sprm_of(pg_disc *d) __asm__("FUN_08205ae0");

struct pg_play {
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
    virtual int angle_ok(unsigned char n);
};


struct pg_title {
    virtual void v0();
    virtual void v1();
    virtual pg_play *play();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual pg_disc *disc();
};

struct pg_owner {
    virtual void v0();
    virtual void v1();
    virtual pg_title *title();
};

struct pg_ix {
    virtual void f0();
};

struct pg_proxy : pg_ix, pg_owner {
    void *owner;
    pg_bits *cur;
    int flag;
    int *res;

    int go(int c) throw(int) __asm__("FUN_08262b80");
};

int pg_proxy::go(int c) throw(int)
{
    switch (c) {
    case 1: {
        cur->skip(8);
        int n = cur->read(8);
        int e = n == *res;
        *res = n + e - 1;
        return 0;
    }
    case 2:
        cur->skip(16);
        return 3;
    case 3: {
        unsigned k;
        cur->skip(4);
        if (pg_sprm_of(title()->disc())->angle() == 15)
            return 0;
        k = cur->read(4);
        int r = title()->play()->angle_ok(k);
        if (r != 0) {
            if (r == (int)0x8000002d)
                return 0;
            return r;
        }
        pg_sprm_of(title()->disc())->set_angle(k);
        *res = cur->read(8) - 1;
        return 0;
    }
    }
    return 0x80000044;
}
