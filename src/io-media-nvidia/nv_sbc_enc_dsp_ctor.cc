/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "encode_audio_base.h"

struct CEncodeAudioSbcDsp : CDspEncodeAudioBase {
    CEncodeAudioSbcDsp();
    virtual ~CEncodeAudioSbcDsp();
};

extern const char sbc_enc_name[] __asm__("s_082acde8");
extern const char sbc_enc_tag[] __asm__("s_082acdf4");

__asm__(".set _ZN19CDspEncodeAudioBaseC2EPKcS1_, FUN_0818f940");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CEncodeAudioSbcDsp, 0x082ace60");
__asm__(".set _ZTT18CEncodeAudioSbcDsp, 0x082aceb8");
__asm__(".global FUN_080db2a0\n.set FUN_080db2a0, _ZN18CEncodeAudioSbcDspC2Ev");
__asm__(".global FUN_080db380\n.set FUN_080db380, _ZN18CEncodeAudioSbcDspC1Ev");

CEncodeAudioSbcDsp::CEncodeAudioSbcDsp() : CDspEncodeAudioBase(sbc_enc_name, sbc_enc_tag)
{
}
