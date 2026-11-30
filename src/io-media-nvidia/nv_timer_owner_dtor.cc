/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 */
__asm__("_ZTV7gd_Base = 0x082bb724");
__asm__("_ZTV8gd_Owner = 0x082bb66c");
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
    virtual ~gd_Base() {}
};

struct gd_Owner : gd_Base {
    char pad4[0x88 - 4];
    gd_Timer timer;
    gd_Mutex mutex;
    virtual ~gd_Owner() {}
};

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

template <int> struct Use {
    static void g(void *p)
    {
        new (p) gd_Owner;
    }
};

template struct Use<0>;
