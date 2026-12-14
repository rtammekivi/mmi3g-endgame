/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAmpLCSend __asm__("d_09cd9580");
extern const char msgAudioSettingsSetGet[] __asm__("s_094e2700");

class CAmpLC {
public:
    int sendAudioSettingsSetGet(const unsigned short &sink, const unsigned short &mask, const unsigned char &volume,
                                const unsigned char &bass, const unsigned char &treble,
                                const unsigned char &balance, const unsigned char &fader, const signed char &loudness,
                                const unsigned char &cutOffFreq, const unsigned char &unused) __asm__("FUN_08383040");

private:
    int sendAudioSettings() __asm__("FUN_08382d58");

    char m_pad[0xac];
    unsigned short m_sink;
    unsigned short m_mask;
    unsigned short m_volume;
    unsigned short m_bass;
    unsigned short m_treble;
    unsigned short m_balance;
    unsigned short m_fader;
    short m_loudness;
    unsigned short m_cutOffFreq;
    int m_volumeChanged;
    int m_bassChanged;
    int m_trebleChanged;
    int m_balanceChanged;
    int m_faderChanged;
    int m_loudnessChanged;
    int m_cutOffFreqChanged;
};

int CAmpLC::sendAudioSettingsSetGet(const unsigned short &sink, const unsigned short &mask,
                                    const unsigned char &volume, const unsigned char &bass,
                                    const unsigned char &treble, const unsigned char &balance,
                                    const unsigned char &fader, const signed char &loudness,
                                    const unsigned char &cutOffFreq, const unsigned char &unused)
{
    CHBTrace t(&traceAmpLCSend);
    t.info(msgAudioSettingsSetGet, sink, mask, volume, bass, treble, balance, fader, cutOffFreq);
    m_sink = sink;
    m_mask = mask;
    m_volume = volume;
    m_bass = bass;
    m_treble = treble;
    m_balance = balance;
    m_fader = fader;
    m_loudness = loudness;
    m_cutOffFreq = cutOffFreq;
    m_volumeChanged = (mask >> 1) & 1;
    m_bassChanged = (mask >> 2) & 1;
    m_trebleChanged = (mask >> 3) & 1;
    m_balanceChanged = (mask >> 4) & 1;
    m_faderChanged = (mask >> 5) & 1;
    m_loudnessChanged = (mask >> 6) & 1;
    m_cutOffFreqChanged = (mask >> 7) & 1;
    return sendAudioSettings();
}
