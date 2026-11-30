/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _ZdlPv=0x08045420 _Znwj=0x08045c60 _Znaj=0x08044fdc */
__asm__("_ZTV7fc_Base = 0x082bf4ec");
__asm__("_ZTV8fc_Cache = 0x082bf018");
__asm__(".set _Z16NvThreadPriorityi, FUN_080a2900");
__asm__(".set _ZN9CNvThreadC2EPKcii, FUN_08166c80");
__asm__(".set _ZN9CNvThreadD2Ev, FUN_08167780");
__asm__(".set _ZN8fc_MutexC1Ev, FUN_08165320");
__asm__(".set _ZN8fc_MutexD1Ev, FUN_08165400");
__asm__(".set _ZN6fc_SemC1Eii, FUN_08165c00");
__asm__(".set _ZN6fc_SemD1Ev, FUN_08165d00");
__asm__(".set _ZN7fc_ListC1Ei, FUN_0824b100");
__asm__(".set _ZN7fc_ListD1Ev, FUN_0824b280");
__asm__(".set _ZN8fc_Cache4readEv, FUN_0824adc0");
__asm__(".set _ZN8fc_Cache5writeEv, FUN_0824ade0");

extern const char fc_name[] __asm__("s_082bf468");

int NvThreadPriority(int p) throw();

struct CNvThread {
    CNvThread(const char *name, int prio, int x);
    virtual ~CNvThread();
    virtual void Create(int x);
    void Start() { Create(0); }
    char pad[0x3c];
};

struct fc_Mutex {
    fc_Mutex();
    ~fc_Mutex();
    int d[2];
};

struct fc_Sem {
    fc_Sem(int a, int b);
    ~fc_Sem();
    int d[2];
};

struct fc_List {
    fc_List(int n);
    ~fc_List();
    int d[4];
};

struct fc_Entry {
    int x0;
    int x4;
    char *buf;
    int x12;
    int x16;
    int x20;
    fc_Mutex mutex;
    unsigned size;
    fc_Entry(unsigned n)
    {
        x0 = 0;
        x4 = 0;
        size = n;
        buf = new char[n];
        x12 = 1;
        x16 = 0;
        x20 = 0;
    }
};

struct fc_Base : CNvThread {
    fc_List list;
    fc_Base() : CNvThread(fc_name, NvThreadPriority(11), 1), list(32) {}
    virtual void b0();
    virtual ~fc_Base() {}
};

struct fc_Cache : fc_Base {
    char pad50[0x70 - 0x50];
    void (fc_Cache::*rd)();
    void (fc_Cache::*wr)();
    fc_Entry *ent[2];
    fc_Sem sem;
    int busy;
    fc_Cache(unsigned n);
    void read();
    void write();
    virtual void k0();
};

fc_Cache::fc_Cache(unsigned n) : sem(0, 2), busy(0)
{
    for (unsigned i = 0; i < 2; i++)
        ent[i] = new fc_Entry(n);
    rd = &fc_Cache::read;
    wr = &fc_Cache::write;
    Start();
}

__asm__(".global FUN_08249fe0\n.set FUN_08249fe0, _ZN8fc_CacheC2Ej\n"
        ".global FUN_0824a280\n.set FUN_0824a280, _ZN8fc_CacheC1Ej");
