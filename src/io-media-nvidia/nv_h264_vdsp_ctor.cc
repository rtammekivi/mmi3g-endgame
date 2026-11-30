/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_video_dsp.h"

struct CMediaVideoH264Dsp : CDspMediaVideoBase {
    CMediaVideoH264Dsp();
    virtual ~CMediaVideoH264Dsp();
};

extern const char h264_name[] __asm__("s_082ab414");
extern const char h264_tag[] __asm__("s_082ab420");

__asm__(".set _ZN18CDspMediaVideoBaseC2EPKcS1_, FUN_080d1d40");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CMediaVideoH264Dsp, 0x082ab0f8");
__asm__(".set _ZTT18CMediaVideoH264Dsp, 0x082ab25c");
__asm__(".global FUN_080d5300\n.set FUN_080d5300, _ZN18CMediaVideoH264DspC2Ev");
__asm__(".global FUN_080d5400\n.set FUN_080d5400, _ZN18CMediaVideoH264DspC1Ev");

CMediaVideoH264Dsp::CMediaVideoH264Dsp() : CDspMediaVideoBase(h264_name, h264_tag)
{
}
