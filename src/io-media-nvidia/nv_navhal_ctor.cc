/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad -lsda=_ZN6gb_HalC2Ei=d_0837e46c,_ZN6gb_HalC1Ei=d_0837e478 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__("_ZTV4gb_A = 0x082bb7a0");
__asm__("_ZTV4gb_C = 0x082bb724");
__asm__("_ZTV4gb_E = 0x082ab9c8");
__asm__("_ZTV6gb_Hal = 0x082bb924");
__asm__(".set _ZN5gb_CbC1Ei, FUN_08206ac0");
__asm__(".set _ZN5gb_CbD1Ev, FUN_0820b920");
__asm__(".set _ZN8gb_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8gb_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN6gb_Q04C1Ej, FUN_0820bd80");
__asm__(".set _ZN6gb_Q04D1Ev, FUN_081fc6e0");
__asm__(".set _ZN6gb_Q08C1Ej, FUN_0820bee0");
__asm__(".set _ZN6gb_Q08D1Ev, FUN_081fc820");
__asm__(".set _ZN4gb_MC1EP4gb_Ei, FUN_08106b40");

struct gb_Mutex {
    int d[2];
    gb_Mutex();
    ~gb_Mutex();
};

struct gb_Q04 {
    int d[12];
    gb_Q04(unsigned n);
    ~gb_Q04();
};

struct gb_Q08 {
    int d[12];
    gb_Q08(unsigned n);
    ~gb_Q08();
};

struct gb_Cb {
    int d[3];
    gb_Cb(int v) throw();
    ~gb_Cb() throw();
};

struct gb_A {
    virtual void a0();
    virtual ~gb_A() {}
};

struct gb_C {
    virtual void c0();
    virtual void c1();
    virtual ~gb_C() {}
    gb_C(int v) : c4(v) {}
    int c4;
};

struct gb_E {
    virtual void e0();
    virtual ~gb_E() {}
};

struct gb_M {
    void *vt;
    char pad[0x100];
    gb_M(gb_E *e, int n);
};

struct gb_Hal : gb_A, gb_C, gb_E {
    gb_Cb cb;
    int f1c[3];
    int f28;
    int f2c[6];
    int f44;
    int f48;
    int f4c;
    int f50[2];
    gb_Mutex mutex;
    int f60;
    char pad64[0x2a4 - 0x64];
    gb_Q04 q04;
    gb_Q08 q08;
    char pad304[0x354 - 0x304];
    int f354;
    int f358;
    int f35c;
    int f360;
    int f364;
    int f368;
    int f36c;
    int f370;
    bool f374;
    bool f378;
    int f37c[6];
    int f394;
    gb_M m;
    gb_Hal(int v);
    virtual void h0();
    virtual void h1();
    virtual void h2();
    virtual void h3();
    virtual void h4();
    virtual void h5();
    virtual void h6();
    virtual void h7();
    virtual void h8();
    virtual void h9();
    virtual void e0();
};

gb_Hal::gb_Hal(int v)
    : gb_C(v), cb(v), f28(0), f44(1), f48(0), f4c(0), f60(0), q04(0x200), q08(8), f354(1), f358(1), f35c(1),
      f360(1), f364(0), f368(1), f36c(1), f370(1), f374(false), f378(false), f394(1), m(this, 100)
{
}

__asm__(".global FUN_08206f40\n.set FUN_08206f40, _ZN6gb_HalC2Ei\n"
        ".global FUN_08207140\n.set FUN_08207140, _ZN6gb_HalC1Ei");
