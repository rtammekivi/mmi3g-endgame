/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    void *m_vt;
};

struct CMediaAudioAc3Dsp : CDspMediaAudioBase {
    CMediaAudioAc3Dsp();
    virtual ~CMediaAudioAc3Dsp();
    char pad[0x6e4];
    int m_x;
    CNvPesParser m_pes;
};

extern const char ac3_name[] __asm__("s_082aca60");
extern const char ac3_tag[] __asm__("s_082aca6c");

__asm__(".set _ZN18CDspMediaAudioBaseC2EPKcS1_, FUN_0818c6a0");
__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserC1Ev, FUN_080dc920");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioAc3Dsp, 0x082ac770");
__asm__(".set _ZTT17CMediaAudioAc3Dsp, 0x082ac8d4");
__asm__(".global FUN_080d9ee0\n.set FUN_080d9ee0, _ZN17CMediaAudioAc3DspC2Ev");
__asm__(".global FUN_080da020\n.set FUN_080da020, _ZN17CMediaAudioAc3DspC1Ev");

CMediaAudioAc3Dsp::CMediaAudioAc3Dsp() : CDspMediaAudioBase(ac3_name, ac3_tag), m_x(0)
{
}
