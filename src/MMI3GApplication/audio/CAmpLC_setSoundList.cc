/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16CHBMessageStreamC1ERKS_=0x0807d454 _ZN16CHBMessageStreamD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSoundList __asm__("d_09cd91b0");
extern const char msgValidSoundModes[] __asm__("s_094985c0");
extern const char msgSoundMode[] __asm__("s_094985f0");
extern const char msgUnexpectedDatatype[] __asm__("s_09498600");
extern const char msgUnexpectedPos[] __asm__("s_09498624");

class CHBMessageStream {
public:
    CHBMessageStream(const CHBMessageStream &other);
    ~CHBMessageStream();
    CHBMessageStream &operator>>(unsigned char &value) __asm__("FUN_0805e960");

private:
    int m_0[6];
};

class CAmpShortProperty {
public:
    int get() const __asm__("FUN_0809d2a8");

private:
    char m_0[24];
};

class CAmpStreamProperty {
public:
    const CHBMessageStream &value() const __asm__("FUN_0809baa4");
};

struct CAmplifierProxy {
    char m_0[424];
    CAmpShortProperty m_soundListPos;
    CAmpStreamProperty m_soundList;
};

class CAudioMixer {
public:
    void setSoundModes(unsigned modes) __asm__("FUN_0837cd98");
};

struct CAmpMixerLink {
    int m_0;
    CAudioMixer *m_mixer;
};

struct CAmpProxyLink {
    int m_0[2];
    CAmplifierProxy *m_proxy;
};

enum { SOUND_LIST_BYTES = 1 };

class CAmpLC {
public:
    void setSoundList() __asm__("FUN_0836fc58");

private:
    char m_0[64];
    CAmpMixerLink m_mixerLink;
    char m_72[52];
    CAmpProxyLink m_proxyLink;
    char m_136[140];
    int m_soundListState;
};

void CAmpLC::setSoundList()
{
    CHBTrace trace(&traceAmpLCSoundList);
    CAmpMixerLink &mixerLink = m_mixerLink;
    if (mixerLink.m_mixer) {
        unsigned modes = 0;
        if (m_soundListState == 1) {
            CAmpProxyLink &proxyLink = m_proxyLink;
            unsigned short pos = proxyLink.m_proxy->m_soundListPos.get();
            if (pos == 0) {
                CHBMessageStream stream(proxyLink.m_proxy->m_soundList.value());
                unsigned char type = 0;
                unsigned char count = 0;
                unsigned char mode = 0;
                stream >> type;
                if (type == SOUND_LIST_BYTES) {
                    trace.info(msgValidSoundModes);
                    stream >> count;
                    for (unsigned char i = 0; i < count; i++) {
                        stream >> mode;
                        trace.info(msgSoundMode, mode);
                        modes |= 1 << mode;
                    }
                } else {
                    trace.error(msgUnexpectedDatatype);
                }
            } else {
                trace.error(msgUnexpectedPos);
            }
        }
        mixerLink.m_mixer->setSoundModes(modes);
    }
}
