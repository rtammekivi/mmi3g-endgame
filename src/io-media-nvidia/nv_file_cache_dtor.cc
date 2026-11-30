/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _ZdaPv=0x08045984 */
__asm__("_ZTV7fc_Base = 0x082bf4ec");
__asm__("_ZTV8fc_Cache = 0x082bf018");
__asm__(".set _ZN8fc_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN6fc_SemD1Ev, FUN_08165d00");
__asm__(".set _ZN7fc_ListD1Ev, FUN_0824b280");
__asm__(".set _ZN8fc_ThingD2Ev, FUN_08167780");

struct fc_Mutex {
    int d[2];
    ~fc_Mutex();
};

struct fc_Sem {
    int d[2];
    ~fc_Sem();
};

struct fc_List {
    int d[4];
    ~fc_List();
};

struct fc_Entry {
    int x0;
    int x4;
    char *buf;
    char pad12[12];
    fc_Mutex mutex;
    ~fc_Entry()
    {
        if (buf)
            delete[] buf;
    }
};

struct fc_Thing {
    virtual void t0();
    ~fc_Thing();
    char pad4[60];
};

struct fc_Base : fc_Thing {
    fc_List list;
    virtual void b0();
    virtual ~fc_Base() {}
};

struct fc_Cache : fc_Base {
    char pad50[0x80 - 0x50];
    fc_Entry *ent[2];
    fc_Sem sem;
    virtual void k0();
    virtual ~fc_Cache();
};

fc_Cache::~fc_Cache()
{
    for (unsigned i = 0; i < 2; i++)
        delete ent[i];
}

__asm__(".global FUN_0824a520\n.set FUN_0824a520, _ZN8fc_CacheD2Ev\n"
        ".global FUN_0824a720\n.set FUN_0824a720, _ZN8fc_CacheD1Ev\n"
        ".global FUN_0824a920\n.set FUN_0824a920, _ZN8fc_CacheD0Ev");
