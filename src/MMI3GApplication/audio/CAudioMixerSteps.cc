/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceMixer __asm__("d_09cd94fc");
extern const CHBTraceInfo traceVolume __asm__("d_09cd94d8");
extern const char msgLimitDemute[] __asm__("s_094a55b4");
extern const char msgLimitTA[] __asm__("s_094a5608");
extern const char msgNavAttenuate[] __asm__("s_094a5654");
extern const char msgAPSAttenuate[] __asm__("s_094a56ac");
extern const char msgWorking[] __asm__("s_094a4fd8");
extern const char msgNothingToDo[] __asm__("s_094a4fe4");
extern const char msgStepActivate[] __asm__("s_094a5164");
extern const char msgActivateStatic[] __asm__("s_094a5188");
extern const char msgActivateActive[] __asm__("s_094a51e4");
extern const char msgActivateDelayed[] __asm__("s_094a523c");
extern const char msgActivateUndefined[] __asm__("s_094a5294");
extern const char msgActivateStereoInUse[] __asm__("s_094a52d0");
extern const char msgStepActivateResult[] __asm__("s_094a530c");
extern const char msgFadeOutFirst[] __asm__("s_094a5074");
extern const char msgStepConflict[] __asm__("s_094a6cb4");
extern const char msgConflictBandwidth[] __asm__("s_094a6cd8");
extern const char msgConflictChanged[] __asm__("s_094a6d20");
extern const char msgConflictNoChange[] __asm__("s_094a6d64");
extern const char msgConflictTAChanged[] __asm__("s_094a6dbc");
extern const char msgConflictTANoChange[] __asm__("s_094a6e0c");
extern const char msgConflictTALater[] __asm__("s_094a6e68");
extern const char msgConflictFadeOutFirst[] __asm__("s_094a6ec4");
extern const char msgConflictRegistration[] __asm__("s_094a6f08");
extern const char msgConflictWas[] __asm__("s_094a6f4c");
extern const char msgConflictNow[] __asm__("s_094a6fa0");
extern const char msgConflictFadedIn[] __asm__("s_094a6ff4");
extern const char msgConflictActiveStereo[] __asm__("s_094a7024");
extern const char msgStepConflictResult[] __asm__("s_094a7060");

class CAudioTable {
public:
    int getSinkGroup(unsigned index) __asm__("FUN_0837d498");
    int isMuted(unsigned index) __asm__("FUN_0837d5a8");
};

class CAudioSettings {
public:
    void setAmpValue(int source, int feature, int value) __asm__("FUN_08377dd4");
    int clampToLimits(int source, int feature) __asm__("FUN_08378200");
    int sameSettings(int a, int b) __asm__("FUN_08378328");
    unsigned getAmpValue(int conn, int feature) __asm__("FUN_08377eac");
    int clampToRange(int conn, int feature) __asm__("FUN_08378108");
    int isConfigured(int conn, int feature) __asm__("FUN_08377d28");
};

class CAudioStates {
public:
    int state(const int &conn) __asm__("FUN_0837dc20");
    void StatusError(const int &conn, const int &error) __asm__("FUN_0837eda0");
    void StatusDelay(const int &conn) __asm__("FUN_0837f060");
    void StatusStop(const int &conn) __asm__("FUN_0837f1bc");
    void StatusStart(const int &conn) __asm__("FUN_0837e840");
};

class CAudioChannels {
public:
    int trigger(int kind, int sink) __asm__("FUN_08385290");
    unsigned short sinkOf(int conn) __asm__("FUN_083856e0");
    int state(int sink) __asm__("FUN_08385710");
    int volumeChannel(unsigned short sink) __asm__("FUN_08385734");
    int getChannel(unsigned short channel, int *p0, int *p1, unsigned short *source, int *p3, int *p4,
                   unsigned short *sink) __asm__("FUN_08385414");
    int setChannel(int conn, unsigned short channel, unsigned char p0, unsigned char p1, unsigned char source,
                   unsigned char p3, unsigned char p4, unsigned char sink) __asm__("FUN_08385564");
};

struct CMixerEntry {
    int m_resource;
    int m_state;
    int m_volume;
    int m_12;
    int m_16;
    unsigned m_target;
    int m_24;
    int m_active;
    int m_32;
};

class CAudioMixer {
public:
    int isStereoSink(const int &channel) __asm__("FUN_08378ca4");
    void loadTransition(const unsigned char &entry) __asm__("FUN_08379320");
    int runMixerStepActivate() __asm__("FUN_08379460");
    int stopAPS(int conn) __asm__("FUN_08378dd4");
    bool noneIdle() __asm__("FUN_08379adc");
    int needsUpdate(const int &conn) __asm__("FUN_08379694");
    void calculateTargetVolume(const int &ch) __asm__("FUN_08379b4c");
    void stopSink(const unsigned char &sink) __asm__("FUN_08378d40");
    void deactivateSink(const unsigned char &sink) __asm__("FUN_08378ccc");
    int canChangeSource(int resource, int conn) __asm__("FUN_0837b978");
    int verifySoundMode(const int &conn) __asm__("FUN_08379ef0");
    void applyOffset(const int &conn) __asm__("FUN_0837a770");
    int runMixerStepConflict() __asm__("FUN_0837c57c");

private:
    CMixerEntry m_entries[12];
    char m_1b0[16];
    char m_1c0;
    char m_1c1;
    char m_1c2;
    int m_1c4;
    unsigned char m_1c8;
    unsigned char m_1c9;
    unsigned char m_source;
    unsigned char m_1cb;
    unsigned char m_1cc;
    unsigned char m_sink;
    char m_1ce[6];
    int m_mode;
    int m_step;
    int m_fadeInConnection;
    int m_1e0;
    short m_apsVolume;
    char m_1e6[2];
    CAudioTable *m_table;
    void *m_1ec;
    CAudioStates *m_states;
    CAudioChannels *m_channels;
    void *m_ampLC;
    CAudioSettings *m_settings;
};

int CAudioMixer::runMixerStepActivate()
{
    CHBTrace t(&traceMixer);
    t.info(msgStepActivate);
    int ret = 0;
    unsigned char stereo = 0;
    for (int i = 0; i < 8; i++) {
        if (m_entries[i].m_resource != -1 && isStereoSink(i + 1) == 1) {
            t.info(msgActivateStereoInUse, i + 1);
            stereo = i + 1;
            break;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (m_entries[i].m_resource == -1 && m_entries[i].m_12 != -1 && ((m_entries[i].m_16 == 1) | (m_entries[i].m_16 == 4)) != 0) {
            if (isStereoSink(i + 1) == 1)
                if (stereo != 0)
                    if (stereo != i + 1)
                        continue;
            {
                loadTransition(i);
                if (m_channels->setChannel(m_entries[i].m_12, i + 1, m_1c8, m_1c9, m_source, m_1cb, m_1cc, m_sink) == 1) {
                    m_channels->trigger(0, i + 1);
                    if (m_entries[i].m_16 == 1)
                        ret = 1;
                } else
                    m_states->StatusError(m_entries[i].m_12, 0);
                switch (m_entries[i].m_16) {
                case 0:
                case 4:
                    t.info(msgActivateStatic, i + 1);
                    break;
                case 1:
                    t.info(msgActivateActive, i + 1);
                    break;
                case 3:
                    m_states->StatusDelay(m_entries[i].m_12);
                    t.info(msgActivateDelayed, i + 1);
                    break;
                default:
                    t.error(msgActivateUndefined);
                    break;
                }
            }
        }
    }
    t.info(msgStepActivateResult, ret ? msgWorking : msgNothingToDo);
    return ret;
}

int CAudioMixer::runMixerStepConflict()
{
    CHBTrace t(&traceMixer);
    t.info(msgStepConflict);
    int ret = 0;
    unsigned char stereo = 0;
    for (int i = 0; i < 8; i++) {
        if (m_entries[i].m_16 == 1 && isStereoSink(i + 1) == 1) {
            t.info(msgConflictActiveStereo, i + 1);
            stereo = i + 1;
            break;
        }
    }
    for (int i = 0; i < 8; i++) {
        bool conflict = false;
        if (m_entries[i].m_resource != m_entries[i].m_12 && m_entries[i].m_resource != -1 && m_entries[i].m_12 != -1)
            conflict = true;
        else {
            bool bw = false;
            if (stereo != 0 && m_entries[i].m_resource != -1)
                if (isStereoSink(i + 1) == 1)
                    if (i + 1 != stereo)
                        bw = true;
            if (bw) {
                m_entries[i].m_24 = 0;
                t.info(msgConflictBandwidth, i + 1, stereo);
                conflict = true;
            }
        }
        if (conflict) {
            if (m_entries[i].m_24 == 0) {
                switch (m_channels->state(i + 1)) {
                case 4:
                    stopSink(i + 1);
                    deactivateSink(i + 1);
                    break;
                case 2:
                case 10:
                    deactivateSink(i + 1);
                    if (m_states->state(m_entries[i].m_resource) == 6)
                        m_states->StatusStop(m_entries[i].m_resource);
                    break;
                default:
                    t.info(msgFadeOutFirst, i + 1);
                    break;
                }
            } else {
                loadTransition(i);
                switch (m_channels->state(i + 1)) {
                case 4:
                    stopSink(i + 1);
                case 2:
                case 10:
                    if (m_channels->setChannel(m_entries[i].m_12, i + 1, m_1c8, m_1c9, m_source, m_1cb, m_1cc, m_sink) == 1) {
                        t.info(msgConflictChanged, i + 1);
                        if (!m_settings->sameSettings(m_entries[i].m_resource, m_entries[i].m_12))
                            m_channels->trigger(7, i + 1);
                    } else
                        t.warning(msgConflictNoChange, i + 1);
                    break;
                case 6:
                    if (canChangeSource(m_entries[i].m_resource, m_entries[i].m_12)) {
                        if (m_entries[i].m_16 == 1) {
                            if (!verifySoundMode(m_entries[i].m_12)) {
                                if (m_channels->setChannel(m_entries[i].m_12, i + 1, m_1c8, m_1c9, m_source, m_1cb, m_1cc, m_sink) == 1)
                                    t.info(msgConflictTAChanged, i + 1);
                                else
                                    t.error(msgConflictTANoChange, i + 1);
                                if (m_table->getSinkGroup(m_entries[i].m_12) == 12) {
                                    m_settings->clampToLimits(m_entries[i].m_12, 0);
                                    m_1e0 = 1;
                                }
                                applyOffset(m_entries[i].m_12);
                                if (stopAPS(m_entries[i].m_12)) {
                                    short v = m_channels->volumeChannel(i + 1);
                                    int a = m_settings->getAmpValue(m_entries[i].m_12, 0);
                                    if (v > a) {
                                        m_apsVolume = a;
                                        m_settings->setAmpValue(m_entries[i].m_12, 0, v);
                                    }
                                }
                                m_channels->trigger(14, i + 1);
                                m_states->StatusStart(m_entries[i].m_12);
                                m_states->StatusStop(m_entries[i].m_resource);
                            }
                            ret = 1;
                        } else
                            t.info(msgConflictTALater, i + 1);
                    } else
                        t.info(msgConflictFadeOutFirst, i + 1);
                    break;
                }
            }
            if (m_channels->state(i + 1) == 11)
                ret = 1;
        } else if (m_entries[i].m_resource != -1 && m_entries[i].m_resource == m_entries[i].m_12) {
            int p0 = 0;
            int p1 = 0;
            unsigned short source = 0;
            int p3 = 0;
            int p4 = 0;
            unsigned short sink = 0;
            loadTransition(i);
            if (m_channels->getChannel(i + 1, &p0, &p1, &source, &p3, &p4, &sink) == 1
                && !(p0 == m_1c8 && p1 == m_1c9 && source == m_source && p3 == m_1cb && p4 == m_1cc && sink == m_sink)) {
                t.warning(msgConflictRegistration, i + 1);
                t.warning(msgConflictWas, p0, p1, source, p3, p4, sink);
                t.warning(msgConflictNow, m_1c8, m_1c9, m_source, m_1cb, m_1cc, m_sink);
                switch (m_channels->state(i + 1)) {
                case 4:
                    stopSink(i + 1);
                    deactivateSink(i + 1);
                    break;
                case 2:
                case 10:
                    deactivateSink(i + 1);
                    if (m_states->state(m_entries[i].m_resource) == 6)
                        m_states->StatusStop(m_entries[i].m_resource);
                    break;
                default:
                    t.error(msgConflictFadedIn, i + 1);
                    break;
                }
                if (m_channels->state(i + 1) == 11)
                    ret = 1;
            }
        }
    }
    t.info(msgStepConflictResult, ret ? msgWorking : msgNothingToDo);
    return ret;
}

void CAudioMixer::calculateTargetVolume(const int &ch)
{
    CHBTrace t(&traceVolume);
    unsigned volume;
    m_entries[ch].m_target = m_settings->getAmpValue(m_entries[ch].m_12, 0);
    if (m_table->isMuted(m_entries[ch].m_12)) {
        if (((m_step == 1) | (m_step == 3)) != 0) {
            if (m_settings->clampToRange(m_entries[ch].m_12, 0)) {
                t.info(msgLimitDemute);
                m_entries[ch].m_target = m_settings->getAmpValue(m_entries[ch].m_12, 0);
            }
        }
    }
    if (stopAPS(m_entries[ch].m_12)) {
        if (m_step == 0) {
            if (m_1e0 != 0) {
                if (noneIdle()) {
                    unsigned limit = m_settings->getAmpValue(121, 0);
                    if (m_entries[ch].m_target < limit) {
                        t.info(msgLimitTA);
                        m_entries[ch].m_target = limit;
                    }
                }
            }
        }
    }
    if (m_settings->isConfigured(m_entries[ch].m_12, 2)) {
        int active = 0;
        if (needsUpdate(18)) {
            active = m_entries[m_channels->sinkOf(18) - 1].m_16 == 1;
        }
        if (!active) {
            if (needsUpdate(16)) {
                active = m_entries[m_channels->sinkOf(16) - 1].m_16 == 1;
            }
        }
        if (!active) {
            if (needsUpdate(21)) {
                active = m_entries[m_channels->sinkOf(21) - 1].m_16 == 1;
            }
        }
        if (active) {
            volume = m_settings->getAmpValue(m_entries[ch].m_12, 2);
            unsigned low = m_settings->getAmpValue(m_entries[ch].m_12, 28);
            unsigned high = m_settings->getAmpValue(m_entries[ch].m_12, 29);
            if (volume < low)
                volume = low;
            else if (volume > high)
                volume = high;
            if (volume < m_entries[ch].m_target) {
                m_entries[ch].m_target = volume;
                t.info(msgNavAttenuate, ch + 1, m_entries[ch].m_target);
            }
        }
    }
    if (m_settings->isConfigured(m_entries[ch].m_12, 1)) {
        int active = 0;
        if (m_states->state(7) == 5)
            active = 1;
        if (!active) {
            if (m_states->state(239) == 5)
                active = 1;
        }
        if (active) {
            volume = m_settings->getAmpValue(m_entries[ch].m_12, 1);
            unsigned low = m_settings->getAmpValue(m_entries[ch].m_12, 26);
            unsigned high = m_settings->getAmpValue(m_entries[ch].m_12, 27);
            if (volume < low)
                volume = low;
            else if (volume > high)
                volume = high;
            if (volume < m_entries[ch].m_target) {
                m_entries[ch].m_target = volume;
                t.info(msgAPSAttenuate, ch + 1, m_entries[ch].m_target);
            }
        }
    }
}
