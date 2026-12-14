/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10RpmByteBufC1Ev=0x0807dd08 _ZN10RpmByteBufD1Ev=0x0807d524 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceMixer __asm__("d_09cd94fc");
extern const char msgWorking[] __asm__("s_094a4fd8");
extern const char msgNothingToDo[] __asm__("s_094a4fe4");
extern const char msgStepFading[] __asm__("s_094a63fc");
extern const char msgStereoFadeOutFirst[] __asm__("s_094a641c");
extern const char msgWaitingForFadedIn[] __asm__("s_094a6460");
extern const char msgSourceNotStarted[] __asm__("s_094a64a8");
extern const char msgNoLongerActive[] __asm__("s_094a64fc");
extern const char msgNoFadeOut[] __asm__("s_094a653c");
extern const char msgStillOnVolume0[] __asm__("s_094a6578");
extern const char msgConflictFadeOut[] __asm__("s_094a65c0");
extern const char msgStillFadedOutStop[] __asm__("s_094a6608");
extern const char msgStereoFadedIn[] __asm__("s_094a6650");
extern const char msgThreeFadedIn[] __asm__("s_094a668c");
extern const char msgSecondStereo[] __asm__("s_094a66dc");
extern const char msgWillFadeIn[] __asm__("s_094a6748");
extern const char msgOtherVolume[] __asm__("s_094a6784");
extern const char msgFadedInNotActive[] __asm__("s_094a67cc");
extern const char msgDemuteNoFade[] __asm__("s_094a6834");
extern const char msgInvalidState[] __asm__("s_094a686c");
extern const char msgStillFadedOut[] __asm__("s_094a68a4");
extern const char msgWillFadeOut[] __asm__("s_094a68ec");
extern const char msgNoReqFadeIn[] __asm__("s_094a6928");
extern const char msgGetFadeTime[] __asm__("s_094a6988");
extern const char msgFadeInWith[] __asm__("s_094a69a4");
extern const char msgFadeInNoTime[] __asm__("s_094a69bc");
extern const char msgStartupSleep[] __asm__("s_094a69e0");
extern const char msgStartupStandby[] __asm__("s_094a6a2c");
extern const char msgDemuteShortpress[] __asm__("s_094a6a6c");
extern const char msgDemuteVolume[] __asm__("s_094a6aac");
extern const char msgFadeOutWith[] __asm__("s_094a6af0");
extern const char msgFadeOutNoTime[] __asm__("s_094a6b08");
extern const char msgMMIStandby[] __asm__("s_094a6b2c");
extern const char msgSetChannelVolume[] __asm__("s_094a6b64");
extern const char msgNoFade[] __asm__("s_094a6ba8");
extern const char msgDemuteNoFadeOut[] __asm__("s_094a6bbc");
extern const char msgMixerStart[] __asm__("s_094a6c00");
extern const char msgClearMixerState[] __asm__("s_094a6c3c");
extern const char msgStepFadingResult[] __asm__("s_094a6c8c");

void traceNoticef(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");
const char *connectionName(const int &connection) __asm__("FUN_0837627c");

class RpmStreamBase {
public:
    virtual void v0();
};

class RpmOutStream {
public:
    virtual void v0();
    void put(const unsigned char &c) __asm__("FUN_0805e97e");
};

class RpmByteBuf : public RpmStreamBase, public RpmOutStream {
public:
    RpmByteBuf();
    ~RpmByteBuf();

    int m_8;
    int m_12;
    int m_16;
    int m_20;
};

class CAudioTable {
public:
    int getSinkGroup(unsigned index) __asm__("FUN_0837d498");
    int isMuted(unsigned index) __asm__("FUN_0837d5a8");
};

class CAudioRequests {
public:
    int isRequested(const int &conn) __asm__("FUN_0838095c");
};

class CAudioSettings {
public:
    unsigned getAmpValue(int conn, int feature) __asm__("FUN_08377eac");
    int isConfigured(int conn, int feature) __asm__("FUN_08377d28");
};

class CAudioStates {
public:
    int state(const int &conn) __asm__("FUN_0837dc20");
    int action(const int &conn) __asm__("FUN_0837dc70");
    void StatusStart(const int &conn) __asm__("FUN_0837e840");
    void StatusFadedIn(const int &conn) __asm__("FUN_0837e728");
};

class CAudioChannels {
public:
    int trigger(int kind, int sink) __asm__("FUN_08385290");
    int state(int sink) __asm__("FUN_08385710");
    int volumeChannel(unsigned short sink) __asm__("FUN_08385734");
    void setVolume(unsigned short sink, int volume) __asm__("FUN_0838575a");
    void restoreSlot(unsigned short sink) __asm__("FUN_0838577c");
};

class CAmpLC {
public:
    void sendTriggerMixer() __asm__("FUN_08382208");
    void sendMixerStart(const RpmByteBuf &buf) __asm__("FUN_0838318c");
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
    char m_curve;
    char m_33[3];
};

class CAudioMixer {
public:
    int isRunning(const int &channel) __asm__("FUN_08378ca4") __attribute__((pure));
    void missingFadeInDetectionStart(const unsigned char &entry) __asm__("FUN_083796dc");
    void missingFadeInDetectionStop() __asm__("FUN_08379798");
    void calculateTargetVolume(const int &ch) __asm__("FUN_08379b4c");
    void fadedOut(const unsigned char &sink) __asm__("FUN_08378d40");
    void stopFadedOut() __asm__("FUN_08378f90");
    void settingChanged(const int &conn, const int &feature) __asm__("FUN_0837a6a4");
    int canChangeSource(int resource, int conn) __asm__("FUN_0837b978");
    int runMixerStepFading() __asm__("FUN_0837babc");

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
    int m_demute;
    int m_fadeInConnection;
    int m_1e0;
    short m_apsVolume;
    char m_1e6[2];
    CAudioTable *m_table;
    CAudioRequests *m_requests;
    CAudioStates *m_states;
    CAudioChannels *m_channels;
    CAmpLC *m_ampLC;
    CAudioSettings *m_settings;
};

int CAudioMixer::runMixerStepFading()
{
    CHBTrace t(&traceMixer);
    t.info(msgStepFading);
    int ret = 0;
    int stereo = 0;
    int waiting = 0;
    unsigned char count = 0;
    unsigned char mask = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (m_channels->state(i + 1) == 6)
            if (isRunning(i + 1) == 1) {
                t.info(msgStereoFadedIn, i + 1);
                stereo = 1;
                break;
            }
    }
    for (i = 0; i < 8; i++) {
        if (m_entries[i].m_12 == m_entries[i].m_resource && m_entries[i].m_12 != -1 && m_entries[i].m_16 == 1
            && m_entries[i].m_active == 0) {
            bool wait = false;
            if (isRunning(i + 1) == 1)
                if (stereo == 1)
                    wait = true;
            if (wait)
                t.info(msgStereoFadeOutFirst);
            else {
                waiting = 1;
                t.info(msgWaitingForFadedIn, i + 1);
                if (m_requests->isRequested(m_entries[i].m_12) == 1) {
                    if (m_states->state(m_entries[i].m_12) == 4) {
                        if (t.isEnabled(32))
                            traceNoticef(&t, msgSourceNotStarted, connectionName(m_entries[i].m_12));
                        m_states->StatusStart(m_entries[i].m_12);
                        if (m_table->getSinkGroup(m_entries[i].m_12) == 12)
                            m_1e0 = 1;
                    }
                    missingFadeInDetectionStart(i + 1);
                    break;
                } else {
                    if (t.isEnabled(32))
                        traceNoticef(&t, msgNoLongerActive, connectionName(m_entries[i].m_12));
                    m_entries[i].m_16 = m_states->action(m_entries[i].m_12);
                }
            }
        }
    }
    if (waiting == 1) {
        for (int i = 0; i < 8; i++) {
            bool conflict = false;
            if (m_entries[i].m_12 != m_entries[i].m_resource && m_entries[i].m_resource != -1
                && m_entries[i].m_12 != -1 && m_channels->state(i + 1) == 6 && m_entries[i].m_16 == 1)
                conflict = true;
            bool running = false;
            if (m_entries[i].m_resource != -1 && m_entries[i].m_12 == -1 && isRunning(i + 1) == 1)
                running = true;
            if (running || conflict) {
                if (canChangeSource(m_entries[i].m_resource, m_entries[i].m_12))
                    t.info(msgNoFadeOut, i + 1);
                else if (m_channels->volumeChannel(i + 1) == 0) {
                    m_entries[i].m_target = 0;
                    t.info(msgStillOnVolume0, i + 1);
                    m_channels->trigger(18, i + 1);
                    m_channels->trigger(19, i + 1);
                    fadedOut(i + 1);
                } else {
                    m_entries[i].m_target = 0;
                    mask |= 1 << i;
                    t.info(msgConflictFadeOut, i + 1);
                    m_channels->trigger(18, i + 1);
                    ret = 1;
                }
            }
            if (m_entries[i].m_resource != -1 && m_entries[i].m_16 != 1 && m_channels->state(i + 1) == 4) {
                if (t.isEnabled(32))
                    traceNoticef(&t, msgStillFadedOutStop, connectionName(m_entries[i].m_resource));
                fadedOut(i + 1);
                stopFadedOut();
                m_ampLC->sendTriggerMixer();
            }
        }
    } else {
        missingFadeInDetectionStop();
        for (int i = 0; i < 8; i++) {
            if (m_entries[i].m_12 == m_entries[i].m_resource && m_entries[i].m_12 != -1 && m_entries[i].m_16 == 1) {
                if (count > 2)
                    t.warning(msgThreeFadedIn);
                else {
                    calculateTargetVolume(i);
                    if (m_entries[i].m_active == 1) {
                        switch (m_channels->state(i + 1)) {
                        case 4:
                            if (isRunning(i + 1) == 1)
                                if (stereo == 1) {
                                    t.info(msgSecondStereo, i + 1);
                                    break;
                                }
                            mask |= 1 << i;
                            count++;
                            t.info(msgWillFadeIn, i + 1);
                            m_channels->trigger(11, i + 1);
                            settingChanged(m_entries[i].m_resource, 0);
                            ret = 1;
                            break;
                        case 6:
                            if (m_entries[i].m_target != m_entries[i].m_volume) {
                                mask |= 1 << i;
                                m_channels->trigger(11, i + 1);
                                t.info(msgOtherVolume, i + 1);
                                ret = 1;
                            } else if (m_states->state(m_entries[i].m_resource) != 8) {
                                t.warning(msgFadedInNotActive, i + 1);
                                m_states->StatusFadedIn(m_entries[i].m_resource);
                                if (m_table->isMuted(m_entries[i].m_12) && m_entries[i].m_volume != 0
                                    && m_demute == 1 && m_states->state(2) != 5) {
                                    m_demute = 0;
                                    t.warning(msgDemuteNoFade);
                                }
                            }
                            count++;
                            break;
                        default:
                            t.error(msgInvalidState, i + 1);
                            break;
                        }
                    }
                }
            } else {
                m_entries[i].m_target = 0;
                switch (m_channels->state(i + 1)) {
                case 6:
                    if (m_channels->volumeChannel(i + 1) == 0) {
                        t.info(msgStillFadedOut, i + 1);
                        m_channels->trigger(18, i + 1);
                        m_channels->trigger(19, i + 1);
                        fadedOut(i + 1);
                    } else {
                        mask |= 1 << i;
                        count++;
                        t.info(msgWillFadeOut, i + 1);
                        m_channels->trigger(18, i + 1);
                        ret = 1;
                    }
                    break;
                case 4:
                    if (t.isEnabled(32))
                        traceNoticef(&t, msgNoReqFadeIn, connectionName(m_entries[i].m_resource));
                    fadedOut(i + 1);
                    m_ampLC->sendTriggerMixer();
                    break;
                }
            }
        }
    }
    if (ret == 1) {
        unsigned maxFade = 0x1234;
        unsigned short fadeTime;
        RpmByteBuf buf;
        unsigned char j;
        for (j = 0; j < 7; j++) {
            if ((mask >> j) & 1) {
                t.info(msgGetFadeTime, j + 1);
                fadeTime = 0xffff;
                m_entries[j].m_curve = 1;
                if (m_entries[j].m_target > m_entries[j].m_volume) {
                    if (m_settings->isConfigured(m_entries[j].m_12, 14)) {
                        fadeTime = m_settings->getAmpValue(m_entries[j].m_12, 14);
                        m_entries[j].m_curve = m_settings->getAmpValue(m_entries[j].m_12, 16);
                        t.info(msgFadeInWith, fadeTime);
                    } else
                        t.warning(msgFadeInNoTime);
                    if (m_table->isMuted(m_entries[j].m_12)) {
                        switch (m_demute) {
                        case 2:
                            fadeTime = 1000;
                            m_entries[j].m_curve = 2;
                            m_demute = 0;
                            t.info(msgStartupSleep);
                            break;
                        case 3:
                            fadeTime = 1000;
                            m_demute = 0;
                            t.info(msgStartupStandby);
                            break;
                        case 1:
                            fadeTime = 500;
                            m_demute = 0;
                            t.info(msgDemuteShortpress);
                            break;
                        case 4:
                            fadeTime = 5;
                            m_demute = 0;
                            t.info(msgDemuteVolume);
                            break;
                        }
                    }
                } else {
                    if (m_settings->isConfigured(m_entries[j].m_resource, 15)) {
                        fadeTime = m_settings->getAmpValue(m_entries[j].m_resource, 15);
                        m_entries[j].m_curve = m_settings->getAmpValue(m_entries[j].m_resource, 17);
                        t.info(msgFadeOutWith, fadeTime);
                    } else
                        t.warning(msgFadeOutNoTime);
                    if (m_states->state(28) == 5)
                        if (m_table->isMuted(m_entries[j].m_resource)) {
                            fadeTime = 1000;
                            t.info(msgMMIStandby);
                        }
                }
                if (fadeTime < maxFade)
                    maxFade = fadeTime;
                t.info(msgSetChannelVolume, m_entries[j].m_target, j + 1);
                m_channels->setVolume(j + 1, m_entries[j].m_target);
                m_channels->restoreSlot(j + 1);
            } else
                t.info(msgNoFade, j + 1);
            if (m_table->isMuted(m_entries[j].m_12) && m_entries[j].m_volume != 0 && m_demute == 1
                && m_states->state(2) != 5) {
                m_demute = 0;
                t.warning(msgDemuteNoFadeOut);
            }
        }
        for (j = 0; j < 7; j++) {
            if ((mask >> j) & 1) {
                buf.put(j + 1);
                buf.put(m_entries[j].m_target);
                buf.put(m_entries[j].m_curve);
                buf.put(maxFade >> 8);
                buf.put(maxFade);
            }
        }
        t.info(msgMixerStart);
        m_ampLC->sendMixerStart(buf);
    } else if (waiting == 1) {
        ret = 1;
        t.info(msgClearMixerState);
        m_1c4 = 0;
    }
    t.info(msgStepFadingResult, ret ? msgWorking : msgNothingToDo);
    return ret;
}
