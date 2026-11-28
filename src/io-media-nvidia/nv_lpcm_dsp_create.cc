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
struct CMediaAudioLpcmDsp : IMedia {
    char pad[0x7b4];
    CMediaAudioLpcmDsp();
};

__asm__(".set _ZN18CMediaAudioLpcmDspC1Ev, FUN_080d81a0");

int lpcm_dsp_create(IMedia **out) __asm__("FUN_080d85c0");
int lpcm_dsp_create(IMedia **out)
{
    if (!out)
        return 0x8000000e;
    *out = new (std::nothrow) CMediaAudioLpcmDsp;
    return *out ? 0 : 0x80000010;
}
