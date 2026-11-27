/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_audio_base.h"

struct CMediaAudioSbcDsp : CDspMediaAudioBase {
    CMediaAudioSbcDsp();
    virtual ~CMediaAudioSbcDsp();
};

extern const char sbc_name[] __asm__("s_082ad460");
extern const char sbc_tag[] __asm__("s_082ad46c");

__asm__(".set _ZN18CDspMediaAudioBaseC2EPKcS1_, FUN_0818c6a0");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioSbcDsp, 0x082ad170");
__asm__(".set _ZTT17CMediaAudioSbcDsp, 0x082ad2d4");
__asm__(".global FUN_080dc1a0\n.set FUN_080dc1a0, _ZN17CMediaAudioSbcDspC2Ev");
__asm__(".global FUN_080dc2a0\n.set FUN_080dc2a0, _ZN17CMediaAudioSbcDspC1Ev");

CMediaAudioSbcDsp::CMediaAudioSbcDsp() : CDspMediaAudioBase(sbc_name, sbc_tag)
{
}
