/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN17CMediaAudioSbcDspD1Ev,_ZTv0_n20_N17CMediaAudioSbcDspD1Ev,_ZThn204_N17CMediaAudioSbcDspD1Ev,_ZThn200_N17CMediaAudioSbcDspD1Ev,_ZThn76_N17CMediaAudioSbcDspD1Ev,_ZThn72_N17CMediaAudioSbcDspD1Ev,_ZThn8_N17CMediaAudioSbcDspD1Ev,_ZN17CMediaAudioSbcDspD0Ev,_ZTv0_n20_N17CMediaAudioSbcDspD0Ev,_ZThn204_N17CMediaAudioSbcDspD0Ev,_ZThn200_N17CMediaAudioSbcDspD0Ev,_ZThn76_N17CMediaAudioSbcDspD0Ev,_ZThn72_N17CMediaAudioSbcDspD0Ev,_ZThn8_N17CMediaAudioSbcDspD0Ev,_ZThn8_N17CMediaAudioSbcDsp2m8Ev -lsda=_ZN17CMediaAudioSbcDspD1Ev=d_0837b924,_ZN17CMediaAudioSbcDspD0Ev=d_0837b92a */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_audio_base.h"

struct CMediaAudioSbcDsp : CDspMediaAudioBase {
    CMediaAudioSbcDsp() : CDspMediaAudioBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioSbcDsp, 0x082ad170");
__asm__(".set _ZTT17CMediaAudioSbcDsp, 0x082ad2d4");
__asm__(".set _ZN17CMediaAudioSbcDsp2m8Ev, FUN_080dc3a0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_sbc_dsp_dtor"))) void nv_sbc_dsp_dtor(void *p)
{
    new (p) CMediaAudioSbcDsp;
}
