/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 _Znwj=0x08045c60 _ZdlPv=0x08045420 */
__asm__(".set _ZN7ge_DblkC1Eiii, FUN_081e86c0");

extern "C" {
namespace std {
void *memset(void *, int, unsigned int);
}
}
using std::memset;

struct ge_Dblk {
    ge_Dblk(int a, int b, int c);
    char pad[0x204];
};

struct gd_filter;
struct gd_sink;

struct gd_ctx {
    void SetSrc(gd_sink *s, void *obj) __asm__("FUN_081e06a0");
    char pad[0x538];
};

struct gd_dctx {
    char pad0[44];
    void *pa;
    void *pb;
    void *pc;
};

struct gd_dec {
    void *vt;
    int alloc;
    gd_sink *sink;
    gd_ctx ctx;
    gd_filter *ops;
    char pad548[0x18bc - 0x548];
    gd_dctx dctx;
    char pad18f4[0x1c3c - 0x18f4];
    ge_Dblk *dblk;
    char pad1c40[0x1c58 - 0x1c40];
    void *obj;

    void Open(int alloc, void *obj) __asm__("FUN_081e5fa0");
};

gd_filter *gd_filter_new_c(int alloc) __asm__("FUN_082523e0");
gd_sink *gd_dpb_create(int alloc) __asm__("FUN_081dde40");

void gd_dec::Open(int a, void *o)
{
    alloc = a;
    obj = o;
    memset(dctx.pa, 0, 0x5a4);
    memset(dctx.pb, 0, 0x1dc);
    memset(dctx.pc, 0, 0xc1c);
    ops = gd_filter_new_c(a);
    sink = gd_dpb_create(a);
    ctx.SetSrc(sink, obj);
    dblk = new ge_Dblk(alloc, (int)this, (int)obj);
}
