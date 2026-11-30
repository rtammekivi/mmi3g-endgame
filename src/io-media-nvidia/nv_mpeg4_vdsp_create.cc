/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -nopad */
/* asmtree-syms: _ZnwjRKSt9nothrow_t=0x08045d08 _ZdlPvRKSt9nothrow_t=0x08045c9c _ZSt7nothrow=0x083806d0 __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
namespace std {
struct nothrow_t {
};
extern const nothrow_t nothrow;
}
void *operator new(unsigned int n, const std::nothrow_t &) throw();
void operator delete(void *p, const std::nothrow_t &) throw();

struct IMedia {
    virtual int f0();
};
struct CMediaVideoMpeg4Dsp : IMedia {
    char pad[0x990];
    CMediaVideoMpeg4Dsp();
};

__asm__(".set _ZN19CMediaVideoMpeg4DspC1Ev, FUN_080d0be0");

int mpeg4_vdsp_create(IMedia **out) __asm__("FUN_080d0ec0");
int mpeg4_vdsp_create(IMedia **out)
{
    if (!out)
        return 0x8000000e;
    *out = new (std::nothrow) CMediaVideoMpeg4Dsp;
    return *out ? 0 : 0x80000010;
}
