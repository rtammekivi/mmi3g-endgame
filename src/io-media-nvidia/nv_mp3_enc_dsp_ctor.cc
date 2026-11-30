/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
#include "encode_audio_base.h"

struct CEncodeAudioMp3Dsp : CDspEncodeAudioBase {
    CEncodeAudioMp3Dsp();
    virtual ~CEncodeAudioMp3Dsp();
};

extern const char mp3_enc_name[] __asm__("s_082acfac");
extern const char mp3_enc_tag[] __asm__("s_082acfb8");

__asm__(".set _ZN19CDspEncodeAudioBaseC2EPKcS1_, FUN_0818f940");
__asm__(".set _ZTV11INvRefCount, 0x082a6894");
__asm__(".set _ZTV18CEncodeAudioMp3Dsp, 0x082ad024");
__asm__(".set _ZTT18CEncodeAudioMp3Dsp, 0x082ad07c");
__asm__(".global FUN_080dbca0\n.set FUN_080dbca0, _ZN18CEncodeAudioMp3DspC2Ev");
__asm__(".global FUN_080dbd80\n.set FUN_080dbd80, _ZN18CEncodeAudioMp3DspC1Ev");

CEncodeAudioMp3Dsp::CEncodeAudioMp3Dsp() : CDspEncodeAudioBase(mp3_enc_name, mp3_enc_tag)
{
}
