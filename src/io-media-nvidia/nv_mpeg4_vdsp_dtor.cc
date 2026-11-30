/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN19CMediaVideoMpeg4DspD1Ev,_ZTv0_n20_N19CMediaVideoMpeg4DspD1Ev,_ZThn200_N19CMediaVideoMpeg4DspD1Ev,_ZThn76_N19CMediaVideoMpeg4DspD1Ev,_ZThn72_N19CMediaVideoMpeg4DspD1Ev,_ZThn8_N19CMediaVideoMpeg4DspD1Ev,_ZN19CMediaVideoMpeg4DspD0Ev,_ZTv0_n20_N19CMediaVideoMpeg4DspD0Ev,_ZThn200_N19CMediaVideoMpeg4DspD0Ev,_ZThn76_N19CMediaVideoMpeg4DspD0Ev,_ZThn72_N19CMediaVideoMpeg4DspD0Ev,_ZThn8_N19CMediaVideoMpeg4DspD0Ev,_ZThn8_N19CMediaVideoMpeg4Dsp2m8Ev -lsda=_ZN19CMediaVideoMpeg4DspD1Ev=d_0837b508,_ZN19CMediaVideoMpeg4DspD0Ev=d_0837b50e */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_video_dsp.h"

struct CMediaVideoMpeg4Dsp : CDspMediaVideoBase {
    CMediaVideoMpeg4Dsp() : CDspMediaVideoBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaVideoBaseD2Ev, FUN_080d2660");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV19CMediaVideoMpeg4Dsp, 0x082a9f50");
__asm__(".set _ZTT19CMediaVideoMpeg4Dsp, 0x082aa0b4");
__asm__(".set _ZN19CMediaVideoMpeg4Dsp2m8Ev, FUN_080d0ce0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_mpeg4_vdsp_dtor"))) void nv_mpeg4_vdsp_dtor(void *p)
{
    new (p) CMediaVideoMpeg4Dsp;
}
