/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -linkonce=_ZN6gb_HalD1Ev,_ZThn12_N6gb_HalD1Ev,_ZThn4_N6gb_HalD1Ev,_ZN6gb_HalD0Ev,_ZThn12_N6gb_HalD0Ev,_ZThn4_N6gb_HalD0Ev,_ZThn12_N6gb_Hal2e0Ev */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV4gb_A = 0x082bb7a0");
__asm__("_ZTV4gb_C = 0x082bb724");
__asm__("_ZTV4gb_E = 0x082ab9c8");
__asm__("_ZTV4gb_M = 0x082b0b08");
__asm__("_ZTV6gb_Hal = 0x082bb924");
__asm__(".set _ZN5gb_MBD2Ev, FUN_08105f40");
__asm__(".set _ZN5gb_CbD1Ev, FUN_0820b920");
__asm__(".set _ZN8gb_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN6gb_Hal2e0Ev, FUN_0820b880");
__asm__(".global FUN_0820b9a0\n.set FUN_0820b9a0, _ZN6gb_HalD1Ev");
__asm__(".global FUN_0820bb80\n.set FUN_0820bb80, _ZN6gb_HalD0Ev");
__asm__(".set _ZN6gb_Q04D1Ev, FUN_081fc6e0");
__asm__(".set _ZN6gb_Q08D1Ev, FUN_081fc820");

struct gb_Mutex {
    int d[2];
    ~gb_Mutex();
};

struct gb_Q04 {
    int d[12];
    ~gb_Q04();
};

struct gb_Q08 {
    int d[12];
    ~gb_Q08();
};

struct gb_Cb {
    int d[18];
    ~gb_Cb() throw();
};

struct gb_MB {
    virtual void m0();
    ~gb_MB();
};

struct gb_M : gb_MB {
    virtual void m1();
    ~gb_M() {}
};

struct gb_A {
    virtual void a0();
    virtual ~gb_A() {}
};

struct gb_C {
    virtual void c0();
    virtual void c1();
    virtual ~gb_C() {}
    int c4;
};

struct gb_E {
    virtual void e0();
    virtual ~gb_E() {}
};

struct gb_Hal : gb_A, gb_C, gb_E {
    gb_Cb cb;
    gb_Mutex mutex;
    char pad60[0x2a4 - 0x60];
    gb_Q04 q04;
    gb_Q08 q08;
    char pad304[0x398 - 0x304];
    gb_M m;
    virtual void h0() {}
    virtual void h1() {}
    virtual void h2() {}
    virtual void h3() {}
    virtual void h4() {}
    virtual void h5() {}
    virtual void h6() {}
    virtual void h7() {}
    virtual void h8() {}
    virtual void h9() {}
    virtual void e0() {}
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

template <int> struct Use {
    static void g(void *p)
    {
        new (p) gb_Hal;
    }
};

template struct Use<0>;
