/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    void *m_vt;
};

struct CMediaAudioMp3Dsp : CDspMediaAudioBase {
    CMediaAudioMp3Dsp();
    virtual ~CMediaAudioMp3Dsp();
    char pad[0x6e4];
    CNvPesParser m_pes;
};

extern const char mp3_name[] __asm__("s_082abd2c");
extern const char mp3_tag[] __asm__("s_082abd38");

__asm__(".set _ZN18CDspMediaAudioBaseC2EPKcS1_, FUN_0818c6a0");
__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserC1Ev, FUN_080dc920");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioMp3Dsp, 0x082aba3c");
__asm__(".set _ZTT17CMediaAudioMp3Dsp, 0x082abba0");
__asm__(".global FUN_080d75e0\n.set FUN_080d75e0, _ZN17CMediaAudioMp3DspC2Ev");
__asm__(".global FUN_080d7720\n.set FUN_080d7720, _ZN17CMediaAudioMp3DspC1Ev");

CMediaAudioMp3Dsp::CMediaAudioMp3Dsp() : CDspMediaAudioBase(mp3_name, mp3_tag)
{
}
