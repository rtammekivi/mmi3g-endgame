/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 _Znaj=0x08044fdc */

struct psdo_obj {
    virtual ~psdo_obj();
};

struct psdo_reader : psdo_obj {
    psdo_reader();
    char d[0x3c0 - 4];
};

struct psdo_sub {
    void Open(int arg, psdo_obj *obj) __asm__("FUN_081e5fa0");
};

struct psdo_sub2 {
    int Open() __asm__("FUN_081d5000");
};

struct psdo_head {
    psdo_obj *obj;
    char pad4[0x1c - 4];
    int f5c;
    int f60;
};

struct psdo_state {
    char pad0[0x40];
    psdo_head hd;
    char pad64[0x4f10 - 0x64];
    unsigned char *b4f54;
    unsigned char *b4f58;
    unsigned char *b4f5c;
    char pad4f1c[0x4fb8 - 0x4f1c];
    psdo_sub sub;
    char pad4fb9[0x6c28 - 0x4fb9];
    psdo_sub2 sub2;
    char pad6c29[0x6c60 - 0x6c29];
    int f6c60;
    char pad6c64[0x7114 - 0x6c64];
    int f7114;
    int f7118;
    char pad711c[0x7d38 - 0x711c];
    int f7d38;
    int arg;
    int f7d40;
    char pad7d44[0x7d50 - 0x7d44];
    int f7d50;
    int f7d54;
    int f7d58;
    unsigned char *buf;
    int buf_len;
    int f7d64;
    unsigned params[11];

    inline void Init(int a) __attribute__((always_inline));
    inline void AllocBuf();
    inline void PostOpen() __attribute__((always_inline));
};

inline void psdo_state::Init(int a)
{
    arg = a;
    f7114 = 0;
    f7118 = 0;
    f7d38 = 0;
    f6c60 = 0;
    hd.f5c = 0;
    hd.f60 = 0;
    f7d40 = 1;
    f7d58 = 0;
    f7d54 = 0;
    f7d64 = 0;
    f7d50 = 0;
}

inline void psdo_state::AllocBuf()
{
    buf = new unsigned char[0x100000];
    buf_len = 0;
}

inline void psdo_state::PostOpen()
{
    b4f54 = 0;
    b4f58 = 0;
    b4f5c = 0;
}

struct psdo_base {
    void *vptr;
    char pad4[0x44 - 4];
};

struct psdo_demux : psdo_base, psdo_state {
    void Prepare() __asm__("FUN_081d59c0");
    int Open(int arg) __asm__("FUN_081ce820");
};

int psdo_demux::Open(int arg)
{
    Init(arg);
    __builtin_memset(params, 0, sizeof(params));
    AllocBuf();
    Prepare();
    if (!sub2.Open())
        return 0;
    if (hd.obj)
        delete hd.obj;
    hd.obj = new psdo_reader;
    sub.Open(arg, hd.obj);
    PostOpen();
    return 1;
}

__asm__(".set _ZN11psdo_readerC1Ev, FUN_0824be40");
