/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers -linkonce=_ZN17CMediaVideoMpgDspD1Ev,_ZTv0_n20_N17CMediaVideoMpgDspD1Ev,_ZThn200_N17CMediaVideoMpgDspD1Ev,_ZThn76_N17CMediaVideoMpgDspD1Ev,_ZThn72_N17CMediaVideoMpgDspD1Ev,_ZThn8_N17CMediaVideoMpgDspD1Ev,_ZN17CMediaVideoMpgDspD0Ev,_ZTv0_n20_N17CMediaVideoMpgDspD0Ev,_ZThn200_N17CMediaVideoMpgDspD0Ev,_ZThn76_N17CMediaVideoMpgDspD0Ev,_ZThn72_N17CMediaVideoMpgDspD0Ev,_ZThn8_N17CMediaVideoMpgDspD0Ev,_ZThn8_N17CMediaVideoMpgDsp2m8Ev -lsda=_ZN17CMediaVideoMpgDspD1Ev=d_0837b5fa,_ZN17CMediaVideoMpgDspD0Ev=d_0837b600 */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
#include "media_video_dsp.h"

struct CMediaVideoMpgDsp : CDspMediaVideoBase {
    CMediaVideoMpgDsp() : CDspMediaVideoBase(0, 0) {}
    void m8() {}
};

__asm__(".set _ZN18CDspMediaVideoBaseD2Ev, FUN_080d2660");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaVideoMpgDsp, 0x082aada8");
__asm__(".set _ZTT17CMediaVideoMpgDsp, 0x082aaf0c");
__asm__(".set _ZN17CMediaVideoMpgDsp2m8Ev, FUN_080d4dc0");

inline void *operator new(unsigned, void *p) throw()
{
    return p;
}

__attribute__((section(".gnu.linkonce.t.nv_mpg_vdsp_dtor"))) void nv_mpg_vdsp_dtor(void *p)
{
    new (p) CMediaVideoMpgDsp;
}
