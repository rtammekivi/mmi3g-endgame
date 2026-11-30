/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN18CMediaAudioLpcmDspD1Ev,_ZTv0_n20_N18CMediaAudioLpcmDspD1Ev,_ZThn204_N18CMediaAudioLpcmDspD1Ev,_ZThn200_N18CMediaAudioLpcmDspD1Ev,_ZThn76_N18CMediaAudioLpcmDspD1Ev,_ZThn72_N18CMediaAudioLpcmDspD1Ev,_ZThn8_N18CMediaAudioLpcmDspD1Ev,_ZN18CMediaAudioLpcmDspD0Ev,_ZTv0_n20_N18CMediaAudioLpcmDspD0Ev,_ZThn204_N18CMediaAudioLpcmDspD0Ev,_ZThn200_N18CMediaAudioLpcmDspD0Ev,_ZThn76_N18CMediaAudioLpcmDspD0Ev,_ZThn72_N18CMediaAudioLpcmDspD0Ev,_ZThn8_N18CMediaAudioLpcmDspD0Ev,_ZThn8_N18CMediaAudioLpcmDsp2m8Ev -lsda=_ZN18CMediaAudioLpcmDspD1Ev=d_0837b718,_ZN18CMediaAudioLpcmDspD0Ev=d_0837b720 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    ~CNvPesParser();
    void *m_vt;
};

struct CMediaAudioLpcmDsp : CDspMediaAudioBase {
    CMediaAudioLpcmDsp() : CDspMediaAudioBase(0, 0) {}
    void m8() {}
    char pad[0x6e4];
    CNvPesParser m_pes;
};

__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserD1Ev, FUN_080dc960");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CMediaAudioLpcmDsp, 0x082abd9c");
__asm__(".set _ZTT18CMediaAudioLpcmDsp, 0x082abf00");
__asm__(".set _ZN18CMediaAudioLpcmDsp2m8Ev, FUN_080d83a0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_lpcm_dsp_dtor"))) void nv_lpcm_dsp_dtor(void *p)
{
    new (p) CMediaAudioLpcmDsp;
}
