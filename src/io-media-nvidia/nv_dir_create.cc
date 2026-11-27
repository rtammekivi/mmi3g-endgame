/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct gv_core {
    virtual void f0();
};
struct gv_va {
    virtual void fa();
};
struct gv_vb {
    virtual void fb();
};
struct gv_vc {
    virtual void fc();
};
struct gv_vd {
    virtual void fd();
};
struct gv_ve {
    virtual void fe();
};
struct gv_dir : gv_core, virtual gv_va, virtual gv_vb, virtual gv_vc, virtual gv_vd, virtual gv_ve {
    char pad[24];
    gv_dir();
};

__asm__(".set _ZN6gv_dirC1Ev, FUN_08232120");

int gv_dir_create(gv_ve **out) __asm__("FUN_08231120");
int gv_dir_create(gv_ve **out)
{
    *out = new (std::nothrow) gv_dir;
    if (!*out)
        return 0x80000010;
    return 0;
}
