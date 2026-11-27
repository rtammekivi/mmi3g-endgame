/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 memset=0x08045954 */

extern "C" void *memset(void *, int, unsigned int) throw();

extern void *const gb_dpb_vt[] __asm__("gb_dpb_vt");
__asm__(".set gb_dpb_vt, 0x082bb060");

struct gb_fs {
    int flags;
    int ref_t;
    int ref_b;
    int x12;
    int x16;
    int x20;
    int out_t;
    int out_b;
    char pad32[88 - 32];
};

struct gb_tri {
    int a;
    int b;
    int c;
    gb_tri() : a(0), b(0), c(0) {}
    ~gb_tri();
};

struct gb_dpb {
    gb_dpb();
    int SetSink(int s) __asm__("FUN_081ddfa0");
    int Reset() throw() __asm__("FUN_081ddfc0");
    int Flush() __asm__("FUN_081de000");
    int SetCount(unsigned int n) __asm__("FUN_081de0c0");
    int SetA(int v) __asm__("FUN_081de0e0");
    int SetBC(int b, int c) __asm__("FUN_081de100");
    int Empty() __asm__("FUN_081dfa20");
    void Bump() __asm__("FUN_081dfa60");

    void *const *vt;
    int sink;
    char pad8[0x1048 - 8];
    int hc;
    int count;
    gb_fs fs[17];
    gb_fs *cur;
    int x162c;
    int out_idx;
    char pad1634[0x163c - 0x1634];
    gb_tri tri;
    char pad1648[0x1664 - 0x1648];
};

gb_dpb *gb_dpb_create(int sink) __asm__("FUN_081dde40");
gb_dpb *gb_dpb_create(int sink)
{
    gb_dpb *d = new gb_dpb;
    d->sink = sink;
    return d;
}

gb_dpb::gb_dpb()
{
    vt = gb_dpb_vt;
    count = 16;
    Reset();
}

__asm__(".set FUN_081ddf20, _ZN6gb_dpbC2Ev");
__asm__(".set FUN_081ddf60, _ZN6gb_dpbC1Ev");
