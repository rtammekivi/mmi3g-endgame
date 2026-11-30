/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN8gd_OuterD0Ev=FUN_081fd360 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV7gd_Base = 0x082bb724");
__asm__("_ZTV8gd_Owner = 0x082bb66c");
__asm__("_ZTV8gd_Base2 = 0x082bb684");
__asm__("_ZTV8gd_Inner = 0x082c0aac");
__asm__("_ZTV8gd_Outer = 0x082bb654");
__asm__(".set _ZN8gd_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN8gd_TimerD1Ev, FUN_081661c0");

struct gd_Mutex {
    int d[2];
    ~gd_Mutex();
};

struct gd_Timer {
    int d[12];
    ~gd_Timer();
};

struct gd_Base {
    virtual void b0();
    ~gd_Base() {}
};

struct gd_Owner : gd_Base {
    char pad4[0x88 - 4];
    gd_Timer timer;
    gd_Mutex mutex;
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
    char pad8[0x40 - 8];
    gd_Timer timer;
    gd_Mutex mutex;
    ~gd_Inner() {}
};

struct gd_Outer : gd_Base {
    char pad4[0x8c - 4];
    gd_Inner inner;
    gd_Owner owner;
    virtual ~gd_Outer() {}
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

template <int> struct Use {
    static void g(void *p)
    {
        new (p) gd_Owner;
        new (p) gd_Outer;
    }
};

template struct Use<0>;
