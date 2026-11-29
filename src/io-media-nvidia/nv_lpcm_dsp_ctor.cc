/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    void *m_vt;
};

struct CMediaAudioLpcmDsp : CDspMediaAudioBase {
    CMediaAudioLpcmDsp();
    virtual ~CMediaAudioLpcmDsp();
    char pad[0x6e4];
    CNvPesParser m_pes;
};

extern const char lpcm_name[] __asm__("s_082ac08c");
extern const char lpcm_tag[] __asm__("s_082ac098");

__asm__(".set _ZN18CDspMediaAudioBaseC2EPKcS1_, FUN_0818c6a0");
__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserC1Ev, FUN_080dc920");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CMediaAudioLpcmDsp, 0x082abd9c");
__asm__(".set _ZTT18CMediaAudioLpcmDsp, 0x082abf00");
__asm__(".global FUN_080d8060\n.set FUN_080d8060, _ZN18CMediaAudioLpcmDspC2Ev");
__asm__(".global FUN_080d81a0\n.set FUN_080d81a0, _ZN18CMediaAudioLpcmDspC1Ev");

CMediaAudioLpcmDsp::CMediaAudioLpcmDsp() : CDspMediaAudioBase(lpcm_name, lpcm_tag)
{
}
