/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "media_audio_base.h"

struct CNvPesParser {
    CNvPesParser();
    void *m_vt;
};

struct CMediaAudioDtsDsp : CDspMediaAudioBase {
    CMediaAudioDtsDsp();
    virtual ~CMediaAudioDtsDsp();
    char pad[0x6e4];
    int m_x;
    CNvPesParser m_pes;
};

extern const char dts_name[] __asm__("s_082ac3e8");
extern const char dts_tag[] __asm__("s_082ac3f4");

__asm__(".set _ZN18CDspMediaAudioBaseC2EPKcS1_, FUN_0818c6a0");
__asm__(".set _ZN18CDspMediaAudioBaseD2Ev, FUN_0818d420");
__asm__(".set _ZN12CNvPesParserC1Ev, FUN_080dc920");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV17CMediaAudioDtsDsp, 0x082ac0f8");
__asm__(".set _ZTT17CMediaAudioDtsDsp, 0x082ac25c");
__asm__(".global FUN_080d8b80\n.set FUN_080d8b80, _ZN17CMediaAudioDtsDspC2Ev");
__asm__(".global FUN_080d8cc0\n.set FUN_080d8cc0, _ZN17CMediaAudioDtsDspC1Ev");

CMediaAudioDtsDsp::CMediaAudioDtsDsp() : CDspMediaAudioBase(dts_name, dts_tag), m_x(0)
{
}
