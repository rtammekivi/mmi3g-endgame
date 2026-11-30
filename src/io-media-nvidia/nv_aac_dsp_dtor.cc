/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN17CMediaAudioAacDspD1Ev,_ZTv0_n20_N17CMediaAudioAacDspD1Ev,_ZThn204_N17CMediaAudioAacDspD1Ev,_ZThn200_N17CMediaAudioAacDspD1Ev,_ZThn76_N17CMediaAudioAacDspD1Ev,_ZThn72_N17CMediaAudioAacDspD1Ev,_ZThn8_N17CMediaAudioAacDspD1Ev,_ZN17CMediaAudioAacDspD0Ev,_ZTv0_n20_N17CMediaAudioAacDspD0Ev,_ZThn204_N17CMediaAudioAacDspD0Ev,_ZThn200_N17CMediaAudioAacDspD0Ev,_ZThn76_N17CMediaAudioAacDspD0Ev,_ZThn72_N17CMediaAudioAacDspD0Ev,_ZThn8_N17CMediaAudioAacDspD0Ev,_ZThn8_N17CMediaAudioAacDsp2m8Ev -lsda=_ZN17CMediaAudioAacDspD1Ev=d_0837b85a,_ZN17CMediaAudioAacDspD0Ev=d_0837b860 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_audio_base.h"

struct CMediaAudioAacDsp : CDspMediaAudioBase {
    CMediaAudioAacDsp() : CDspMediaAudioBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioAacDsp, 0x082acac4");
__asm__(".set _ZTT17CMediaAudioAacDsp, 0x082acc28");
__asm__(".set _ZN17CMediaAudioAacDsp2m8Ev, FUN_080daca0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_aac_dsp_dtor"))) void nv_aac_dsp_dtor(void *p)
{
    new (p) CMediaAudioAacDsp;
}
