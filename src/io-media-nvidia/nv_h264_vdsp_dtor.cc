/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN18CMediaVideoH264DspD1Ev,_ZTv0_n20_N18CMediaVideoH264DspD1Ev,_ZThn200_N18CMediaVideoH264DspD1Ev,_ZThn76_N18CMediaVideoH264DspD1Ev,_ZThn72_N18CMediaVideoH264DspD1Ev,_ZThn8_N18CMediaVideoH264DspD1Ev,_ZN18CMediaVideoH264DspD0Ev,_ZTv0_n20_N18CMediaVideoH264DspD0Ev,_ZThn200_N18CMediaVideoH264DspD0Ev,_ZThn76_N18CMediaVideoH264DspD0Ev,_ZThn72_N18CMediaVideoH264DspD0Ev,_ZThn8_N18CMediaVideoH264DspD0Ev,_ZThn8_N18CMediaVideoH264Dsp2m8Ev -lsda=_ZN18CMediaVideoH264DspD1Ev=d_0837b624,_ZN18CMediaVideoH264DspD0Ev=d_0837b62a */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_video_dsp.h"

struct CMediaVideoH264Dsp : CDspMediaVideoBase {
    CMediaVideoH264Dsp() : CDspMediaVideoBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaVideoBaseD2Ev, FUN_080d2660");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CMediaVideoH264Dsp, 0x082ab0f8");
__asm__(".set _ZTT18CMediaVideoH264Dsp, 0x082ab25c");
__asm__(".set _ZN18CMediaVideoH264Dsp2m8Ev, FUN_080d5500");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_h264_vdsp_dtor"))) void nv_h264_vdsp_dtor(void *p)
{
    new (p) CMediaVideoH264Dsp;
}
