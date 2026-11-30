/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN19CMediaVideoDivx3DspD1Ev,_ZTv0_n20_N19CMediaVideoDivx3DspD1Ev,_ZThn200_N19CMediaVideoDivx3DspD1Ev,_ZThn76_N19CMediaVideoDivx3DspD1Ev,_ZThn72_N19CMediaVideoDivx3DspD1Ev,_ZThn8_N19CMediaVideoDivx3DspD1Ev,_ZN19CMediaVideoDivx3DspD0Ev,_ZTv0_n20_N19CMediaVideoDivx3DspD0Ev,_ZThn200_N19CMediaVideoDivx3DspD0Ev,_ZThn76_N19CMediaVideoDivx3DspD0Ev,_ZThn72_N19CMediaVideoDivx3DspD0Ev,_ZThn8_N19CMediaVideoDivx3DspD0Ev,_ZThn8_N19CMediaVideoDivx3Dsp2m8Ev -lsda=_ZN19CMediaVideoDivx3DspD1Ev=d_0837b532,_ZN19CMediaVideoDivx3DspD0Ev=d_0837b538 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_video_dsp.h"

struct CMediaVideoDivx3Dsp : CDspMediaVideoBase {
    CMediaVideoDivx3Dsp() : CDspMediaVideoBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaVideoBaseD2Ev, FUN_080d2660");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV19CMediaVideoDivx3Dsp, 0x082aa2d4");
__asm__(".set _ZTT19CMediaVideoDivx3Dsp, 0x082aa438");
__asm__(".set _ZN19CMediaVideoDivx3Dsp2m8Ev, FUN_080d1680");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_divx3_vdsp_dtor"))) void nv_divx3_vdsp_dtor(void *p)
{
    new (p) CMediaVideoDivx3Dsp;
}
