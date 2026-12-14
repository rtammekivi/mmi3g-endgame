/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceChannelContext __asm__("d_09cd95cc");
extern const CHBTraceInfo traceAudioChannel __asm__("d_09cd95c0");
extern const char msgInvalidChannel[] __asm__("s_094e2ffc");
extern const char msgSetSoundSettings[] __asm__("s_094e334c");
extern const char msgSoundSettingsState[] __asm__("s_094e3388");
extern const char msgSoundSettingsNoAmp[] __asm__("s_094e33d0");
extern const char msgSoundSettingsSame[] __asm__("s_094e3410");
extern const char msgSoundSettingsSink[] __asm__("s_094e3464");
extern const char msgSoundSettingsRange[] __asm__("s_094e34c4");
extern const unsigned audioChannelCount __asm__("d_094990e4");

class CAmpLC {
public:
    int sendAudioSettingsSetGet(const unsigned short &sink, const unsigned short &mask, const unsigned char &volume,
                                const unsigned char &bass, const unsigned char &treble,
                                const unsigned char &balance, const unsigned char &fader, const signed char &loudness,
                                const unsigned char &cutOffFreq, const unsigned char &unused) __asm__("FUN_08383040");
};

class CAudioSettings {
public:
    int isFeatureConfigured(int source, int feature) __asm__("FUN_08377d28");
    int getAmpValue(int source, int feature) __asm__("FUN_08377eac");
};

struct CChannelControl {
    char m_0[12];
    int m_state;
};

struct CChannelSink {
    virtual void v0();
    virtual void v1();
    virtual bool triggerState(int kind);
    CChannelControl *m_control;
    char m_8[0xb4];
    int m_conn;
};

struct CChannelVolume {
    unsigned short m_mask;
    unsigned char m_setVolume, m_bass, m_treble, m_balance, m_fader, m_loudness, m_cutOff, m_unused;
    unsigned char m_volume;
    char m_11[21];
    unsigned short m_sink;
    char m_34[6];
    unsigned short sink() const { return m_sink; }
};

class CAudioChannels {
public:
    unsigned short sinkOf(int conn) __asm__("FUN_083856e0");
    int state(int sink) __asm__("FUN_08385710");
    int volumeChannel(unsigned char channel) __asm__("FUN_08385734");
    void setVolume(unsigned char channel, int volume) __asm__("FUN_0838575a");
    bool triggerChannelState(int kind, int channel) __asm__("FUN_08385290");
    int setSoundSettings(unsigned short sink, unsigned source) __asm__("FUN_08385880");

private:
    char m_0[8];
    CAmpLC *m_ampLC;
    CChannelSink **m_sinks;
    CChannelVolume *m_volumes;
    CAudioSettings *m_settings;
    void *m_arg;
    unsigned short m_28;
};

unsigned short CAudioChannels::sinkOf(int conn)
{
    unsigned short sink;
    for (sink = 12; sink != 0; sink--)
        if (m_sinks[sink]->m_conn == conn)
            break;
    return sink;
}

int CAudioChannels::state(int sink)
{
    int result = 12;
    if (sink != 0)
        if (sink <= 12)
            result = m_sinks[sink]->m_control->m_state;
    return result;
}

int CAudioChannels::volumeChannel(unsigned char channel)
{
    int result = 0;
    if (channel <= 8)
        result = m_volumes[channel].m_volume;
    return result;
}

void CAudioChannels::setVolume(unsigned char channel, int volume)
{
    if (channel <= 8)
        m_volumes[channel].m_volume = volume;
}

bool CAudioChannels::triggerChannelState(int kind, int channel)
{
    CHBTrace trace(&traceChannelContext);
    bool result = false;
    if (channel == 0) {
        for (int i = 1; i <= 12; i++)
            result |= m_sinks[i]->triggerState(kind);
    } else if (channel <= 12) {
        result = m_sinks[channel]->triggerState(kind);
        if (m_sinks[channel]->m_control->m_state == 0)
            m_sinks[channel]->m_conn = -1;
    } else {
        trace.error(msgInvalidChannel);
    }
    return result;
}

int CAudioChannels::setSoundSettings(unsigned short sink, unsigned source)
{
    int ret = 0;
    CHBTrace t(&traceAudioChannel);
    int channel = sinkOf(source);
    t.info(msgSetSoundSettings, sink, source, channel);
    if (audioChannelCount > source) {
        if (sink == m_volumes[channel].sink()) {
            int changed = 0;
            unsigned short mask = 0;
            unsigned char volume = 0;
            unsigned char bass = 0;
            unsigned char treble = 0;
            unsigned char balance = 0;
            unsigned char fader = 0;
            int loudness = 0;
            unsigned char cutOff = 0;
            unsigned char unused = 0;
            if (m_settings->isFeatureConfigured(source, 0)) {
                changed = 2;
                volume = m_volumes[channel].m_volume;
            }
            if (m_settings->isFeatureConfigured(source, 5)) {
                changed |= 4;
                bass = m_settings->getAmpValue(source, 5);
            }
            if (m_settings->isFeatureConfigured(source, 6)) {
                changed |= 8;
                treble = m_settings->getAmpValue(source, 6);
            }
            if (m_settings->isFeatureConfigured(source, 3)) {
                changed |= 16;
                balance = m_settings->getAmpValue(source, 3);
            }
            if (m_settings->isFeatureConfigured(source, 4)) {
                changed |= 32;
                fader = m_settings->getAmpValue(source, 4);
            }
            if (m_settings->isFeatureConfigured(source, 13)) {
                changed |= 64;
                loudness = (unsigned char)m_settings->getAmpValue(source, 13);
            }
            if (m_settings->isFeatureConfigured(source, 30)) {
                changed |= 128;
                cutOff = m_settings->getAmpValue(source, 30);
            }
            unused = 0;
            if (state(channel) == 2 || state(channel) == 10) {
                changed &= ~2;
                changed |= 1;
                mask = changed;
                m_volumes[channel].m_setVolume = 0;
                m_volumes[channel].m_bass = bass;
                m_volumes[channel].m_treble = treble;
                m_volumes[channel].m_balance = balance;
                m_volumes[channel].m_fader = fader;
                m_volumes[channel].m_loudness = loudness;
                m_volumes[channel].m_cutOff = cutOff;
                m_volumes[channel].m_unused = unused;
            } else if (state(channel) == 6 || state(channel) == 9) {
                if (m_volumes[channel].m_setVolume != volume) {
                    mask |= 2;
                    m_volumes[channel].m_setVolume = volume;
                }
                if (m_volumes[channel].m_bass != bass) {
                    mask |= 4;
                    m_volumes[channel].m_bass = bass;
                }
                if (m_volumes[channel].m_treble != treble) {
                    mask |= 8;
                    m_volumes[channel].m_treble = treble;
                }
                if (m_volumes[channel].m_balance != balance) {
                    mask |= 16;
                    m_volumes[channel].m_balance = balance;
                }
                if (m_volumes[channel].m_fader != fader) {
                    mask |= 32;
                    m_volumes[channel].m_fader = fader;
                }
                if (m_volumes[channel].m_loudness != loudness) {
                    mask |= 64;
                    m_volumes[channel].m_loudness = loudness;
                }
                if (m_volumes[channel].m_cutOff != cutOff) {
                    mask |= 128;
                    m_volumes[channel].m_cutOff = cutOff;
                }
                if (m_volumes[channel].m_unused != unused) {
                    mask |= 256;
                    m_volumes[channel].m_unused = unused;
                }
                mask &= changed;
            } else
                t.error(msgSoundSettingsState);
            if (mask) {
                m_volumes[channel].m_mask |= mask;
                if (m_ampLC) {
                    ret = m_ampLC->sendAudioSettingsSetGet(sink, mask, volume, bass, treble, balance, fader, loudness,
                                                           cutOff, unused);
                    m_28 = channel;
                } else {
                    t.error(msgSoundSettingsNoAmp);
                    ret = 0;
                }
            } else {
                t.info(msgSoundSettingsSame, source, sink);
                ret = 0;
            }
        } else
            t.warning(msgSoundSettingsSink);
    } else
        t.error(msgSoundSettingsRange);
    return ret;
}
