/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_video_dsp.h"

struct CMediaVideoMpeg4Dsp : CDspMediaVideoBase {
    CMediaVideoMpeg4Dsp();
    virtual ~CMediaVideoMpeg4Dsp();
};

extern const char mpeg4_name[] __asm__("s_082aa26c");
extern const char mpeg4_tag[] __asm__("s_082aa27c");

__asm__(".set _ZN18CDspMediaVideoBaseC2EPKcS1_, FUN_080d1d40");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV19CMediaVideoMpeg4Dsp, 0x082a9f50");
__asm__(".set _ZTT19CMediaVideoMpeg4Dsp, 0x082aa0b4");
__asm__(".global FUN_080d0ae0\n.set FUN_080d0ae0, _ZN19CMediaVideoMpeg4DspC2Ev");
__asm__(".global FUN_080d0be0\n.set FUN_080d0be0, _ZN19CMediaVideoMpeg4DspC1Ev");

CMediaVideoMpeg4Dsp::CMediaVideoMpeg4Dsp() : CDspMediaVideoBase(mpeg4_name, mpeg4_tag)
{
}
