/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_video_dsp.h"

struct CMediaVideoDivx3Dsp : CDspMediaVideoBase {
    CMediaVideoDivx3Dsp();
    virtual ~CMediaVideoDivx3Dsp();
};

extern const char divx3_name[] __asm__("s_082aa5f0");
extern const char divx3_tag[] __asm__("s_082aa600");

__asm__(".set _ZN18CDspMediaVideoBaseC2EPKcS1_, FUN_080d1d40");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV19CMediaVideoDivx3Dsp, 0x082aa2d4");
__asm__(".set _ZTT19CMediaVideoDivx3Dsp, 0x082aa438");
__asm__(".global FUN_080d1480\n.set FUN_080d1480, _ZN19CMediaVideoDivx3DspC2Ev");
__asm__(".global FUN_080d1580\n.set FUN_080d1580, _ZN19CMediaVideoDivx3DspC1Ev");

CMediaVideoDivx3Dsp::CMediaVideoDivx3Dsp() : CDspMediaVideoBase(divx3_name, divx3_tag)
{
}
