/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN18CEncodeAudioMp3DspD1Ev,_ZTv0_n20_N18CEncodeAudioMp3DspD1Ev,_ZThn8_N18CEncodeAudioMp3DspD1Ev,_ZN18CEncodeAudioMp3DspD0Ev,_ZTv0_n20_N18CEncodeAudioMp3DspD0Ev,_ZThn8_N18CEncodeAudioMp3DspD0Ev -lsda=_ZN18CEncodeAudioMp3DspD1Ev=d_0837b8f0,_ZN18CEncodeAudioMp3DspD0Ev=d_0837b8f6 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "encode_audio_base.h"

struct CEncodeAudioMp3Dsp : CDspEncodeAudioBase {
    CEncodeAudioMp3Dsp() : CDspEncodeAudioBase(0, 0) {}
};

__asm__(".set _ZN19CDspEncodeAudioBaseD2Ev, FUN_08190520");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CEncodeAudioMp3Dsp, 0x082ad024");
__asm__(".set _ZTT18CEncodeAudioMp3Dsp, 0x082ad07c");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_mp3_enc_dsp_dtor"))) void nv_mp3_enc_dsp_dtor(void *p)
{
    new (p) CEncodeAudioMp3Dsp;
}
