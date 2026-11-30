/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
__asm__("_ZTV7gd_Base = 0x082bb724");
__asm__("_ZTV8gd_Owner = 0x082bb66c");
__asm__("_ZTV8gd_Base2 = 0x082bb684");
__asm__("_ZTV8gd_Inner = 0x082c0aac");
__asm__("_ZTV8gd_Outer = 0x082bb654");
__asm__(".set _ZN8gd_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN8gd_TimerD1Ev, FUN_081661c0");
__asm__(".set _ZN11NvTrackInfoC1Ev, FUN_08113500");
__asm__(".set _ZN6NvHmsfC1Ev, FUN_08112da0");
__asm__(".set _ZN8gd_InnerC1Ei, _ZN5CSprmC1EP8sr_title");
__asm__(".set _ZN8gd_OwnerC1Ei, _ZN5CGprmC1EP8sr_title");

struct gd_Mutex {
    int d[2];
    ~gd_Mutex();
};

struct gd_Timer {
    int d[12];
    ~gd_Timer();
};

struct NvTrackInfo {
    int d[33];
    NvTrackInfo();
};

struct NvHmsf {
    unsigned char h, m, s, f;
    NvHmsf();
};

struct gd_Base {
    virtual void b0();
    gd_Base();
    gd_Base(int a) : c4(a) {}
    ~gd_Base() {}
    const int c4;
};

struct gd_Owner : gd_Base {
    char pad8[0x88 - 8];
    gd_Timer timer;
    gd_Mutex mutex;
    int xc0;
    gd_Owner(int a);
    virtual void b0();
    virtual ~gd_Owner() {}
};

struct gd_Base2 {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    ~gd_Base2() {}
};

struct gd_Inner : gd_Base2, gd_Base {
    char pad12[0x40 - 12];
    gd_Timer timer;
    gd_Mutex mutex;
    gd_Inner(int a);
    virtual void f0();
    ~gd_Inner() {}
};

struct gd_Outer : gd_Base {
    NvTrackInfo info;
    gd_Inner inner;
    gd_Owner owner;
    int x1c8;
    char pad1cc[0x1f8 - 0x1cc];
    NvHmsf t0;
    int x1fc;
    NvHmsf t1;
    NvHmsf t2;
    NvHmsf t3;
    gd_Outer(int a);
    virtual ~gd_Outer();
};

gd_Outer::gd_Outer(int a) : gd_Base(a), inner(a), owner(a), x1c8(0)
{
}

__asm__(".global FUN_08205520\n.set FUN_08205520, _ZN8gd_OuterC2Ei\n"
        ".global FUN_08205760\n.set FUN_08205760, _ZN8gd_OuterC1Ei");
