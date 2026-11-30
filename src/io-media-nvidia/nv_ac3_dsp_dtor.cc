/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN17CMediaAudioAc3DspD1Ev,_ZTv0_n20_N17CMediaAudioAc3DspD1Ev,_ZThn204_N17CMediaAudioAc3DspD1Ev,_ZThn200_N17CMediaAudioAc3DspD1Ev,_ZThn76_N17CMediaAudioAc3DspD1Ev,_ZThn72_N17CMediaAudioAc3DspD1Ev,_ZThn8_N17CMediaAudioAc3DspD1Ev,_ZN17CMediaAudioAc3DspD0Ev,_ZTv0_n20_N17CMediaAudioAc3DspD0Ev,_ZThn204_N17CMediaAudioAc3DspD0Ev,_ZThn200_N17CMediaAudioAc3DspD0Ev,_ZThn76_N17CMediaAudioAc3DspD0Ev,_ZThn72_N17CMediaAudioAc3DspD0Ev,_ZThn8_N17CMediaAudioAc3DspD0Ev,_ZThn8_N17CMediaAudioAc3Dsp3m14Ev,_ZThn8_N17CMediaAudioAc3Dsp2m8Ev -lsda=_ZN17CMediaAudioAc3DspD1Ev=d_0837b806,_ZN17CMediaAudioAc3DspD0Ev=d_0837b80e */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    ~CNvPesParser();
    void *m_vt;
};

struct CMediaAudioAc3Dsp : CDspMediaAudioBase {
    CMediaAudioAc3Dsp() : CDspMediaAudioBase(0, 0) {}
    void m14() {}
    void m8() {}
    char pad[0x6e8];
    CNvPesParser m_pes;
};

__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserD1Ev, FUN_080dc960");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioAc3Dsp, 0x082ac770");
__asm__(".set _ZTT17CMediaAudioAc3Dsp, 0x082ac8d4");
__asm__(".set _ZN17CMediaAudioAc3Dsp3m14Ev, FUN_080da180");
__asm__(".set _ZN17CMediaAudioAc3Dsp2m8Ev, FUN_080da260");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_ac3_dsp_dtor"))) void nv_ac3_dsp_dtor(void *p)
{
    new (p) CMediaAudioAc3Dsp;
}
