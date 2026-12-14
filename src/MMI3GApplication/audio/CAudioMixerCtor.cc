/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN11CAudioMixerC1EPvP12CAudioStatesP6CAmpLCS0_S0_=0x08378a84 _ZN14CAudioChannelsC1EP6CAmpLCPvS2_=0x08384ecc _ZN14CAudioChannelsnwEj=0x0807e738 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceMixerCtor __asm__("d_09cd9508");
extern const char msgMixerCtor[] __asm__("s_094a4e80");
extern const char fileAudioMixer[] __asm__("s_094a4e9c");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CAudioStates;
class CAmpLC;
class CAudioSettings;

class CAudioTable {
public:
    static CAudioTable *instance() __asm__("FUN_0837da6c");
};

class CAudioChannels {
public:
    CAudioChannels(CAmpLC *ampLC, void *a, void *b);
    void *operator new(unsigned size) throw();
    CAudioSettings *settings() __asm__("FUN_08385e54");

private:
    char m_0[32];
};

struct CMixerEntry {
    int m_resource;
    int m_state;
    int m_volume;
    int m_12;
    int m_16;
    int m_20;
    int m_24;
    int m_active;
    int m_32;
};

class CAudioMixer {
public:
    CAudioMixer(void *p1, CAudioStates *states, CAmpLC *ampLC, void *a, void *b);
    void clearSteps() __asm__("FUN_08378a50");

private:
    CMixerEntry m_entries[12];
    char m_1b0[16];
    char m_1c0;
    char m_1c1;
    char m_1c2;
    int m_1c4;
    unsigned char m_1c8[6];
    int m_1d0;
    int m_mode;
    int m_step;
    int m_fadeInConnection;
    int m_1e0;
    short m_apsVolume;
    CAudioTable *m_table;
    void *m_1ec;
    CAudioStates *m_states;
    CAudioChannels *m_channels;
    CAmpLC *m_ampLC;
    CAudioSettings *m_settings;
};

CAudioMixer::CAudioMixer(void *p1, CAudioStates *states, CAmpLC *ampLC, void *a, void *b)
    : m_1c4(0), m_1d0(0), m_mode(-1), m_step(2), m_fadeInConnection(-1), m_1e0(1), m_apsVolume(-1), m_table(0),
      m_1ec(p1), m_states(states), m_channels(0), m_ampLC(ampLC), m_settings(0)
{
    CHBTrace t(&traceMixerCtor);
    t.info(msgMixerCtor);
    m_table = CAudioTable::instance();
    if (!m_table)
        hbAssertFailed(80, fileAudioMixer);
    m_channels = new CAudioChannels(ampLC, a, b);
    if (!m_channels)
        hbAssertFailed(83, fileAudioMixer);
    m_settings = m_channels->settings();
    if (!m_settings)
        hbAssertFailed(86, fileAudioMixer);
    m_1c0 = 0;
    m_1c1 = 0;
    m_1c2 = 0;
    for (int i = 0; i < 12; i++) {
        m_entries[i].m_12 = -1;
        m_entries[i].m_16 = 0;
        m_entries[i].m_20 = 0;
        m_entries[i].m_24 = 0;
    }
    m_fadeInConnection = -1;
    clearSteps();
}
