/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_video_dsp.h"

struct CMediaVideoMpgDsp : CDspMediaVideoBase {
    CMediaVideoMpgDsp();
    virtual ~CMediaVideoMpgDsp();
};

extern const char mpg_name[] __asm__("s_082ab0c4");
extern const char mpg_tag[] __asm__("s_082ab0d0");

__asm__(".set _ZN18CDspMediaVideoBaseC2EPKcS1_, FUN_080d1d40");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaVideoMpgDsp, 0x082aada8");
__asm__(".set _ZTT17CMediaVideoMpgDsp, 0x082aaf0c");
__asm__(".global FUN_080d4ae0\n.set FUN_080d4ae0, _ZN17CMediaVideoMpgDspC2Ev");
__asm__(".global FUN_080d4be0\n.set FUN_080d4be0, _ZN17CMediaVideoMpgDspC1Ev");

CMediaVideoMpgDsp::CMediaVideoMpgDsp() : CDspMediaVideoBase(mpg_name, mpg_tag)
{
}
