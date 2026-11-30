/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_audio_base.h"

struct CMediaAudioAacDsp : CDspMediaAudioBase {
    CMediaAudioAacDsp();
    virtual ~CMediaAudioAacDsp();
};

extern const char aac_name[] __asm__("s_082acdb4");
extern const char aac_tag[] __asm__("s_082acdc0");

__asm__(".set _ZN18CDspMediaAudioBaseC2EPKcS1_, FUN_0818c6a0");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioAacDsp, 0x082acac4");
__asm__(".set _ZTT17CMediaAudioAacDsp, 0x082acc28");
__asm__(".global FUN_080daaa0\n.set FUN_080daaa0, _ZN17CMediaAudioAacDspC2Ev");
__asm__(".global FUN_080daba0\n.set FUN_080daba0, _ZN17CMediaAudioAacDspC1Ev");

CMediaAudioAacDsp::CMediaAudioAacDsp() : CDspMediaAudioBase(aac_name, aac_tag)
{
}
