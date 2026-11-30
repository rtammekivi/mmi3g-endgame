/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN17CMediaAudioMp3DspD1Ev,_ZTv0_n20_N17CMediaAudioMp3DspD1Ev,_ZThn204_N17CMediaAudioMp3DspD1Ev,_ZThn200_N17CMediaAudioMp3DspD1Ev,_ZThn76_N17CMediaAudioMp3DspD1Ev,_ZThn72_N17CMediaAudioMp3DspD1Ev,_ZThn8_N17CMediaAudioMp3DspD1Ev,_ZN17CMediaAudioMp3DspD0Ev,_ZTv0_n20_N17CMediaAudioMp3DspD0Ev,_ZThn204_N17CMediaAudioMp3DspD0Ev,_ZThn200_N17CMediaAudioMp3DspD0Ev,_ZThn76_N17CMediaAudioMp3DspD0Ev,_ZThn72_N17CMediaAudioMp3DspD0Ev,_ZThn8_N17CMediaAudioMp3DspD0Ev,_ZThn8_N17CMediaAudioMp3Dsp2m8Ev -lsda=_ZN17CMediaAudioMp3DspD1Ev=d_0837b6c4,_ZN17CMediaAudioMp3DspD0Ev=d_0837b6cc */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    ~CNvPesParser();
    void *m_vt;
};

struct CMediaAudioMp3Dsp : CDspMediaAudioBase {
    CMediaAudioMp3Dsp() : CDspMediaAudioBase(0, 0) {}
    void m8() {}
    char pad[0x6e4];
    CNvPesParser m_pes;
};

__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserD1Ev, FUN_080dc960");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioMp3Dsp, 0x082aba3c");
__asm__(".set _ZTT17CMediaAudioMp3Dsp, 0x082abba0");
__asm__(".set _ZN17CMediaAudioMp3Dsp2m8Ev, FUN_080d7860");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_mp3_dsp_dtor"))) void nv_mp3_dsp_dtor(void *p)
{
    new (p) CMediaAudioMp3Dsp;
}
