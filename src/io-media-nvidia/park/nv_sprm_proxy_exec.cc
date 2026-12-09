/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce= -lsda=FUN_082623e0=d_0837f1b8 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 __cxa_begin_catch=0x08045bb8 __cxa_end_catch=0x08045480 */
__asm__(".set _ZTIi, d_082a9f28");
__asm__(".set _ZTV8sr_owner, 0x082bb72c - 8");
__asm__(".set _ZTV5sp_ix, 0x082bb6a4 - 8");
__asm__(".set _ZTV8sp_proxy, 0x082c0b18 - 8");
union sp_args {
    int i[3];
};

struct sp_msg {
    unsigned id;
    sp_args u;
};

struct sp_request {
    unsigned id;
    sp_request();
    sp_request(unsigned i);
};

sp_request::sp_request(unsigned i) : id(i)
{
}

struct sr_title;

struct sr_owner {
    sr_title *const owner;
    sr_owner(sr_title *o) : owner(o) {}
    virtual ~sr_owner() {}
    virtual sr_title *title();
    virtual void o3();
};

struct sp_ix {
    virtual ~sp_ix() {}
    virtual int f0() = 0;
    virtual int f1() = 0;
    virtual int f2() = 0;
    virtual int f3() = 0;
    virtual int f4() = 0;
    virtual int f5() = 0;
    virtual int f6() = 0;
    virtual int f7() = 0;
    virtual int f8() = 0;
    virtual int f9() = 0;
    virtual int f10() = 0;
    virtual int f11() = 0;
    virtual int f12() = 0;
    virtual int f13() = 0;
    virtual int f14() = 0;
    virtual int f15(int a) = 0;
    virtual int f16(int a) = 0;
    virtual int f17(int a) = 0;
    virtual int f18(int a) = 0;
    virtual int f19(int a) = 0;
    virtual int f20(int a) = 0;
    virtual int f21(int a, int b) = 0;
    virtual int f22(int a, int b) = 0;
    virtual int f23() = 0;
    virtual int f24(int a) = 0;
    virtual int f25(int a, int b, int c) = 0;
    virtual int f26(int a) = 0;
    virtual int f27(int a, int b) = 0;
    virtual int f28(int a, int b) = 0;
    virtual int f29(int a, int b) = 0;
};

struct sp_sink {
    virtual void v0();
    virtual void v1();
    virtual void add(struct sp_proxy *p, int n);
};

struct sp_rng {
    unsigned s[625];
    sp_rng(unsigned seed);
    void seed(unsigned v);
};

struct sp_buf {
    virtual ~sp_buf() {}
    char d[28];
    sp_buf(int a, int *p, int b, int n);
};
__asm__(".set _ZN6sp_bufC1EiPiii, FUN_08181fe0");
__asm__(".set _ZTV6sp_buf, 0x082b836c - 8");

struct sp_proxy : sp_ix, sr_owner {
    sp_buf *cur;
    int flag;
    int *res;
    sp_rng rng;
    sp_proxy(sr_title *o) throw(int);
    int f0() __asm__("FUN_082618c0");
    int f1() __asm__("FUN_082618e0");
    int f2() __asm__("FUN_08261900");
    int f3() __asm__("FUN_08261920");
    int f4() __asm__("FUN_08261940");
    int f5() __asm__("FUN_08261960");
    int f6() __asm__("FUN_08261980");
    int f7() __asm__("FUN_082619a0");
    int f8() __asm__("FUN_082619c0");
    int f9() __asm__("FUN_082619e0");
    int f10() __asm__("FUN_08261a00");
    int f11() __asm__("FUN_08261a20");
    int f12() __asm__("FUN_08261a40");
    int f13() __asm__("FUN_08261a60");
    int f14() __asm__("FUN_08261a80");
    int f15(int a) __asm__("FUN_08261aa0");
    int f16(int a) __asm__("FUN_08261ac0");
    int f17(int a) __asm__("FUN_08261ae0");
    int f18(int a) __asm__("FUN_08261b00");
    int f19(int a) __asm__("FUN_08261b20");
    int f20(int a) __asm__("FUN_08261b40");
    int f21(int a, int b) __asm__("FUN_08261b60");
    int f22(int a, int b) __asm__("FUN_08261b80");
    int f23() __asm__("FUN_08261ba0");
    int f24(int a) __asm__("FUN_08261bc0");
    int f25(int a, int b, int c) __asm__("FUN_08261be0");
    int f26(int a) __asm__("FUN_08261c20");
    int f27(int a, int b) __asm__("FUN_08261c40");
    int f28(int a, int b) __asm__("FUN_08261c60");
    int f29(int a, int b) __asm__("FUN_08261c80");
    virtual int call(sp_msg *m);
    int exec(int a, int *r) __asm__("FUN_082623e0");
    int run() __asm__("FUN_08262540");
};

int sp_proxy::exec(int a, int *r)
{
    try {
        sp_buf b(0, r, 0, 8);
        register __typeof__(1) k_1 __asm__("r9") = 1;
        { int z_; __asm__ volatile ("" : "=z" (z_)); }
        cur = &b;
        if (!(r == 0)) { res = r; } else {
            flag = k_1;
            res = &flag;
        }
        return run();
    } catch (int e) {
        return e;
    }
}
