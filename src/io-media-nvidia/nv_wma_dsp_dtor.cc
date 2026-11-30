/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN17CMediaAudioWmaDspD1Ev,_ZTv0_n20_N17CMediaAudioWmaDspD1Ev,_ZThn204_N17CMediaAudioWmaDspD1Ev,_ZThn200_N17CMediaAudioWmaDspD1Ev,_ZThn76_N17CMediaAudioWmaDspD1Ev,_ZThn72_N17CMediaAudioWmaDspD1Ev,_ZThn8_N17CMediaAudioWmaDspD1Ev,_ZN17CMediaAudioWmaDspD0Ev,_ZTv0_n20_N17CMediaAudioWmaDspD0Ev,_ZThn204_N17CMediaAudioWmaDspD0Ev,_ZThn200_N17CMediaAudioWmaDspD0Ev,_ZThn76_N17CMediaAudioWmaDspD0Ev,_ZThn72_N17CMediaAudioWmaDspD0Ev,_ZThn8_N17CMediaAudioWmaDspD0Ev,_ZThn8_N17CMediaAudioWmaDsp2m8Ev -lsda=_ZN17CMediaAudioWmaDspD1Ev=d_0837b67e,_ZN17CMediaAudioWmaDspD0Ev=d_0837b684 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_audio_base.h"

struct CMediaAudioWmaDsp : CDspMediaAudioBase {
    CMediaAudioWmaDsp() : CDspMediaAudioBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioWmaDsp, 0x082ab6a4");
__asm__(".set _ZTT17CMediaAudioWmaDsp, 0x082ab808");
__asm__(".set _ZN17CMediaAudioWmaDsp2m8Ev, FUN_080d68c0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_wma_dsp_dtor"))) void nv_wma_dsp_dtor(void *p)
{
    new (p) CMediaAudioWmaDsp;
}
