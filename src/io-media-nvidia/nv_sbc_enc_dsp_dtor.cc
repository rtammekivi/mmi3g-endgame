/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN18CEncodeAudioSbcDspD1Ev,_ZTv0_n20_N18CEncodeAudioSbcDspD1Ev,_ZThn8_N18CEncodeAudioSbcDspD1Ev,_ZN18CEncodeAudioSbcDspD0Ev,_ZTv0_n20_N18CEncodeAudioSbcDspD0Ev,_ZThn8_N18CEncodeAudioSbcDspD0Ev -lsda=_ZN18CEncodeAudioSbcDspD1Ev=d_0837b8ae,_ZN18CEncodeAudioSbcDspD0Ev=d_0837b8b4 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "encode_audio_base.h"

struct CEncodeAudioSbcDsp : CDspEncodeAudioBase {
    CEncodeAudioSbcDsp() : CDspEncodeAudioBase(0, 0) {}
};

__asm__(".set _ZN19CDspEncodeAudioBaseD2Ev, FUN_08190520");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CEncodeAudioSbcDsp, 0x082ace60");
__asm__(".set _ZTT18CEncodeAudioSbcDsp, 0x082aceb8");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_sbc_enc_dsp_dtor"))) void nv_sbc_enc_dsp_dtor(void *p)
{
    new (p) CEncodeAudioSbcDsp;
}
