/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceMixerResult __asm__("d_09cd94f0");
extern const CHBTraceInfo traceMixer __asm__("d_09cd94fc");
extern const char msgResultSoundMode[] __asm__("s_094a5b34");
extern const char msgChannelsBusy[] __asm__("s_094a70a4");
extern const char msgChannelEvent[] __asm__("s_094a5bcc");
extern const char msgInvalidSink[] __asm__("s_094a50fc");
extern const char msgInvalidSource[] __asm__("s_094a5130");
extern const char msgSettingsAfterFadeInit[] __asm__("s_094a5d74");
extern const char msgSettingsAfterFadeImmediate[] __asm__("s_094a5dc8");
extern const char msgSettingsInvalidState[] __asm__("s_094a5e44");
extern const char msgSettingsImmediate[] __asm__("s_094a5e8c");
extern const char msgSettingsImmediateAfterFade[] __asm__("s_094a5ee8");
extern const char msgStepDeactivate[] __asm__("s_094a5050");
extern const char msgFadeOutFirst[] __asm__("s_094a5074");
extern const char msgStepDeactivateResult[] __asm__("s_094a5094");
extern const char msgStepSoundMode[] __asm__("s_094a58b8");
extern const char msgStepSoundModeResult[] __asm__("s_094a58dc");
extern const char msgWorking[] __asm__("s_094a4fd8");
extern const char msgNothingToDo[] __asm__("s_094a4fe4");
extern const char msgStepSetting[] __asm__("s_094a4fb4");
extern const char msgStepSettingResult[] __asm__("s_094a4ff4");
extern const CHBTraceInfo traceMixerDump __asm__("d_09cd94e4");
extern const char msgFadeInRequested[] __asm__("s_094a5410");
extern const char msgFadeInTimeout[] __asm__("s_094a545c");
extern const char msgNoMissingFadeIn[] __asm__("s_094a54a0");
extern const char msgTransitionTable[] __asm__("s_094a54e8");
extern const char msgAmplifierSinks[] __asm__("s_094a5508");
extern const char msgTrue[] __asm__("s_094a5528");
extern const char msgFalse[] __asm__("s_094a5530");
extern const char msgTransition[] __asm__("s_094a5538");
extern const char msgSyncConnections[] __asm__("s_094a5574");
extern const char msgStars[] __asm__("s_094a5594");
void traceErrorf(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079a2c");
void traceNoticef(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");
const char *connectionName(const int &connection) __asm__("FUN_0837627c");
const char *channelStateName(const int &state) __asm__("FUN_083814fc");
const char *fadeStateName(const int &state) __asm__("FUN_083815ac");
extern const char msgLinearFade[] __asm__("s_094a5908");
extern const char msgLinearFadedIn[] __asm__("s_094a5928");
extern const char msgLinearFadedOut[] __asm__("s_094a5958");
extern const char msgLinearNoFade[] __asm__("s_094a5988");
extern const char msgLinearUnexpected[] __asm__("s_094a59c0");
extern const char msgIncOffset[] __asm__("s_094a5fe8");
extern const char msgRunMixer[] __asm__("s_094a7088");

class CAudioTable {
public:
    int getFadeFlag(unsigned index) __asm__("FUN_0837d26c");
    int getStaticFlag(unsigned index) __asm__("FUN_0837d2f4");
    int getSinkGroup(unsigned index) __asm__("FUN_0837d498");
};

class CAudioStates {
public:
    int state(const int &conn) __asm__("FUN_0837dc20");
    void StatusFadedIn(const int &conn) __asm__("FUN_0837e728");
    unsigned char getParam0(const int &conn) __asm__("FUN_0837dd48");
    unsigned char getParam1(const int &conn) __asm__("FUN_0837dd74");
    unsigned char getSource(const int &conn) __asm__("FUN_0837dda0");
    unsigned char getParam3(const int &conn) __asm__("FUN_0837de58");
    unsigned char getParam4(const int &conn) __asm__("FUN_0837de84");
    unsigned char getSink(const int &conn) __asm__("FUN_0837deb0");
    void StatusStop(const int &conn) __asm__("FUN_0837f1bc");
    void StatusStart(const int &conn) __asm__("FUN_0837e840");
    void StatusError(const int &conn, const int &error) __asm__("FUN_0837eda0");
};

struct CMixerEntry {
    int m_resource;
    int m_state;
    int m_volume;
    int m_12;
    int m_16;
    int m_20[2];
    int m_active;
    int m_32;
};

class CAudioChannels {
public:
    void reset() __asm__("FUN_08385184");
    int busy(int kind) __asm__("FUN_083857a4");
    int request(int kind, unsigned char sink) __asm__("FUN_08385290");
    int trigger(int kind, int sink) __asm__("FUN_08385290");
    int resourceOf(unsigned short sink) __asm__("FUN_0838533c");
    int state(int sink) __asm__("FUN_08385710");
    int volumeChannel(unsigned short sink) __asm__("FUN_08385734");
};

class CAmpLC {
public:
    void sendTriggerMixer() __asm__("FUN_08382208");
    void sendMixerReady() __asm__("FUN_08382278");
};

class CAudioSettings {
public:
    void setAmpValue(int source, int feature, int value) __asm__("FUN_08377dd4");
    void incOffset(const int &conn) __asm__("FUN_08378528");
};

class CAudioMixer {
public:
    void ResultSoundMode() __asm__("FUN_0837a584");
    void resetMixer() __asm__("FUN_08378c2c");
    int startMixer(const int &mode) __asm__("FUN_0837ccd4");
    void ChannelEvent(const unsigned char &channel) __asm__("FUN_0837a5e4");
    int runMixer() __asm__("FUN_0837cbdc");
    int stopAPS(int conn) __asm__("FUN_08378dd4");
    void clearSteps() __asm__("FUN_08378a50");
    void updateChannels() __asm__("FUN_083791b4");
    void loadTransition(const unsigned char &entry) __asm__("FUN_08379320");
    void StatusAudioSettings(const unsigned short &sink, const unsigned short &flags) __asm__("FUN_0837a880");
    void deactivateSink(const unsigned char &sink) __asm__("FUN_08378ccc");
    void missingFadeInDetectionTimeout() __asm__("FUN_0837981c");
    void missingFadeInDetectionStop() __asm__("FUN_08378f90");
    void settingChanged(const int &conn, const int &feature) __asm__("FUN_0837a6a4");
    void ResultLinearFade() __asm__("FUN_0837a3ec");
    void fadedOut(const unsigned char &sink) __asm__("FUN_08378d40");
    void incOffsetValues(const int &conn) __asm__("FUN_0837b018");
    void applyOffset(const int &conn) __asm__("FUN_0837a770");
    void dumpTransitions() __asm__("FUN_08379958");
    int runMixerStepConnect() __asm__("FUN_0837c57c");
    int runMixerStepRelease() __asm__("FUN_08379460");
    int runMixerStepSetting() __asm__("FUN_08378e28");
    int runMixerStepSoundMode() __asm__("FUN_0837a328");
    int runMixerStepVolume() __asm__("FUN_0837babc");
    int runMixerStepDeactivate() __asm__("FUN_08378fe4");
    int isActive(const int &channel) __asm__("FUN_08379180");
    int isRunning(const int &channel) __asm__("FUN_08378ca4");
    int verifySoundMode(const int &conn) __asm__("FUN_08379ef0");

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
    CAmpLC *m_ampLC;
    CAudioSettings *m_settings;
};

void CAudioMixer::ResultSoundMode()
{
    CHBTrace t(&traceMixerResult);
    t.info(msgResultSoundMode);
    m_1c1 = 0;
    m_1c4 = 0;
    m_ampLC->sendTriggerMixer();
}

void CAudioMixer::resetMixer()
{
    m_channels->reset();
    m_fadeInConnection = -1;
    m_1e0 = 1;
    if (m_apsVolume > -1) {
        m_settings->setAmpValue(0xe0, 0, m_apsVolume);
        m_apsVolume = -1;
    }
    m_1c4 = 0;
    m_1c0 = 0;
    m_1c1 = 0;
    m_mode = -1;
    m_step = 0;
    m_1c2 = 0;
    clearSteps();
}

int CAudioMixer::startMixer(const int &mode)
{
    CHBTrace t(&traceMixer);
    int ret;
    m_mode = mode;
    if (m_channels->busy(0) == 0) {
        if (m_states->state(28) == 5)
            m_step = 3;
        else if (m_states->state(2) == 5)
            m_step = 1;
        ret = runMixer();
    } else {
        t.info(msgChannelsBusy);
        ret = 1;
    }
    return ret;
}

void CAudioMixer::ChannelEvent(const unsigned char &channel)
{
    CHBTrace t(&traceMixer);
    t.info(msgChannelEvent, channel);
    m_channels->request(17, channel);
    if (m_apsVolume > -1 && stopAPS(m_channels->resourceOf(channel))) {
        m_settings->setAmpValue(m_channels->resourceOf(channel), 0, m_apsVolume);
        m_apsVolume = -1;
    }
}

void CAudioMixer::updateChannels()
{
    for (int i = 0; i < 12; i++) {
        CMixerEntry &e = m_entries[i];
        e.m_resource = m_channels->resourceOf(i + 1);
        e.m_state = m_channels->state(i + 1);
        e.m_volume = m_channels->volumeChannel(i + 1);
        if (e.m_resource != -1) {
            if (isActive(i + 1) == 1)
                e.m_active = 1;
            else if (m_states->state(e.m_resource) == 7 || m_states->state(e.m_resource) == 8)
                e.m_active = 1;
            else
                e.m_active = m_table->getFadeFlag(e.m_resource) ^ 1;
        } else
            e.m_active = 0;
    }
}

int CAudioMixer::runMixer()
{
    CHBTrace t(&traceMixer);
    int ret;
    t.info(msgRunMixer);
    updateChannels();
    dumpTransitions();
    m_1c4 = 1;
    ret = runMixerStepConnect();
    if (ret == 0) {
        m_1c4 = 2;
        updateChannels();
        ret = runMixerStepRelease();
        if (ret == 0) {
            m_1c4 = 3;
            updateChannels();
            ret = runMixerStepSetting();
            if (ret == 0) {
                m_1c4 = 4;
                updateChannels();
                ret = runMixerStepSoundMode();
                if (ret == 0) {
                    m_1c4 = 5;
                    updateChannels();
                    ret = runMixerStepVolume();
                    if (ret == 0) {
                        m_1c4 = 6;
                        updateChannels();
                        ret = runMixerStepDeactivate();
                        if (ret == 0)
                            m_1c4 = 0;
                    }
                }
            }
        }
    }
    return ret;
}

void CAudioMixer::incOffsetValues(const int &conn)
{
    CHBTrace t(&traceMixerResult);
    t.info(msgIncOffset);
    int i = 0;
    m_settings->incOffset(conn);
    for (; i < 8; i++) {
        if (conn == -3 || m_entries[i].m_12 == conn) {
            switch (m_channels->state(i + 1)) {
            case 0:
                break;
            case 10:
                m_channels->trigger(7, i + 1);
                applyOffset(m_entries[i].m_12);
                break;
            case 6:
                m_channels->trigger(14, i + 1);
                applyOffset(m_entries[i].m_12);
                break;
            default:
                applyOffset(m_entries[i].m_12);
                break;
            }
        }
    }
    m_ampLC->sendTriggerMixer();
}

void CAudioMixer::applyOffset(const int &conn)
{
    settingChanged(conn, 0);
    settingChanged(conn, 3);
    settingChanged(conn, 4);
    settingChanged(conn, 5);
    settingChanged(conn, 6);
    settingChanged(conn, 13);
    settingChanged(conn, 7);
    settingChanged(conn, 20);
    settingChanged(conn, 11);
    settingChanged(conn, 10);
    settingChanged(conn, 8);
    settingChanged(conn, 9);
    settingChanged(conn, 35);
    settingChanged(conn, 1);
    settingChanged(conn, 2);
    settingChanged(conn, 21);
    settingChanged(conn, 22);
}

void CAudioMixer::ResultLinearFade()
{
    unsigned char noFade = 0;
    int i = 0;
    CHBTrace t(&traceMixer);
    t.info(msgLinearFade);
    int resource = -1;
    m_1c0 = 0;
    for (; i < 8; i++) {
        resource = m_channels->resourceOf(i + 1);
        switch (m_channels->state(i + 1)) {
        case 5:
            m_channels->trigger(12, i + 1);
            t.info(msgLinearFadedIn, i + 1);
            m_states->StatusFadedIn(resource);
            break;
        case 7:
            m_channels->trigger(19, i + 1);
            t.info(msgLinearFadedOut, i + 1);
            fadedOut(i + 1);
            break;
        default:
            t.info(msgLinearNoFade, i + 1);
            noFade++;
            break;
        }
    }
    if (noFade == 8)
        t.error(msgLinearUnexpected);
    m_1c4 = 0;
}

void CAudioMixer::missingFadeInDetectionTimeout()
{
    CHBTrace t(&traceMixer);
    if (m_fadeInConnection != -1) {
        for (unsigned char i = 0; i < 12; i++) {
            if (m_fadeInConnection == m_entries[i].m_resource) {
                if (m_states->state(m_entries[i].m_resource) == 7 || m_states->state(m_entries[i].m_resource) == 8) {
                    if (t.isEnabled(32))
                        traceNoticef(&t, msgFadeInRequested, connectionName(m_fadeInConnection));
                } else {
                    if (t.isEnabled(2))
                        traceErrorf(&t, msgFadeInTimeout, connectionName(m_fadeInConnection));
                    m_states->StatusError(m_fadeInConnection, 6);
                    missingFadeInDetectionStop();
                    m_ampLC->sendMixerReady();
                }
                break;
            }
        }
        m_fadeInConnection = -1;
    } else
        t.warning(msgNoMissingFadeIn);
    m_ampLC->sendTriggerMixer();
}

void CAudioMixer::dumpTransitions()
{
    unsigned char i = 0;
    CHBTrace t(&traceMixerDump);
    t.info(msgTransitionTable);
    t.info(msgAmplifierSinks);
    for (; i < 8; i++)
        if (t.isEnabled(64))
            t.debug(msgTransition, i + 1, connectionName(m_entries[i].m_resource), channelStateName(m_entries[i].m_state),
                    m_entries[i].m_volume, connectionName(m_entries[i].m_12), fadeStateName(m_entries[i].m_16),
                    m_entries[i].m_20[0], m_entries[i].m_active ? msgTrue : msgFalse);
    t.info(msgSyncConnections);
    for (i = 8; i < 12; i++)
        if (t.isEnabled(64))
            t.debug(msgTransition, i + 1, connectionName(m_entries[i].m_resource), channelStateName(m_entries[i].m_state),
                    m_entries[i].m_volume, connectionName(m_entries[i].m_12), fadeStateName(m_entries[i].m_16),
                    m_entries[i].m_20[0], m_entries[i].m_active ? msgTrue : msgFalse);
    t.info(msgStars);
}

int CAudioMixer::runMixerStepSetting()
{
    CHBTrace t(&traceMixer);
    t.info(msgStepSetting);
    int ret = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (m_channels->state(i + 1) == 2 && m_entries[i].m_16 == 1) {
            m_channels->trigger(5, i + 1);
            ret = 1;
            break;
        }
    }
    for (i = 0; i < 8; i++) {
        if (m_channels->state(i + 1) == 10 && m_entries[i].m_16 == 1) {
            m_channels->trigger(10, i + 1);
            m_states->StatusStart(m_entries[i].m_resource);
            if (m_table->getSinkGroup(m_entries[i].m_resource) == 12)
                m_1e0 = 1;
        }
    }
    for (i = 8; i < 12; i++) {
        if (m_channels->state(i + 1) == 2 && m_entries[i].m_16 == 4 && m_states->state(m_entries[i].m_resource) == 4)
            m_states->StatusStart(m_entries[i].m_resource);
    }
    t.info(msgStepSettingResult, ret ? msgWorking : msgNothingToDo);
    return ret;
}

int CAudioMixer::runMixerStepDeactivate()
{
    CHBTrace t(&traceMixer);
    t.info(msgStepDeactivate);
    int ret = 0;
    for (int i = 0; i < 12; i++) {
        if (m_entries[i].m_resource != -1 && m_entries[i].m_16 == 0) {
            switch (m_channels->state(i + 1)) {
            case 4:
                fadedOut(i + 1);
                if (m_table->getStaticFlag(m_entries[i].m_resource) == 0)
                    deactivateSink(i + 1);
                break;
            case 2:
            case 10:
                if (m_table->getStaticFlag(m_entries[i].m_resource) == 0)
                    deactivateSink(i + 1);
                if (m_states->state(m_entries[i].m_resource) == 6)
                    m_states->StatusStop(m_entries[i].m_resource);
                break;
            default:
                t.info(msgFadeOutFirst, i + 1);
                break;
            }
            if (m_channels->state(i + 1) == 11)
                ret = 1;
        }
    }
    for (int j = 0; j < 8; j++) {
        if (m_channels->state(j + 1) == 2) {
            m_channels->trigger(5, j + 1);
            ret = 1;
            break;
        }
    }
    t.info(msgStepDeactivateResult, ret ? msgWorking : msgNothingToDo);
    return ret;
}

void CAudioMixer::StatusAudioSettings(const unsigned short &sink, const unsigned short &flags)
{
    CHBTrace t(&traceMixerResult);
    int s = m_channels->state(sink);
    int resource = m_channels->resourceOf(sink);
    m_1c2 = 0;
    if (flags & 1) {
        switch (s) {
        case 3:
            t.info(msgSettingsAfterFadeInit, sink);
            m_channels->trigger(8, sink);
            break;
        case 9:
            t.warning(msgSettingsAfterFadeImmediate, sink);
            m_channels->trigger(15, sink);
            break;
        default:
            t.error(msgSettingsInvalidState, sink);
            break;
        }
    } else {
        switch (s) {
        case 9:
            t.info(msgSettingsImmediate, sink);
            m_channels->trigger(15, sink);
            break;
        case 3:
            t.warning(msgSettingsImmediateAfterFade, sink);
            m_channels->trigger(8, sink);
            break;
        default:
            t.error(msgSettingsInvalidState, sink);
            break;
        }
    }
    if (s == 3 && m_channels->state(sink) == 10)
        applyOffset(resource);
}

void CAudioMixer::loadTransition(const unsigned char &entry)
{
    CHBTrace t(&traceMixer);
    m_1c8 = m_states->getParam0(m_entries[entry].m_12);
    m_1c9 = m_states->getParam1(m_entries[entry].m_12);
    m_source = m_states->getSource(m_entries[entry].m_12);
    m_1cb = m_states->getParam3(m_entries[entry].m_12);
    m_1cc = m_states->getParam4(m_entries[entry].m_12);
    m_sink = m_states->getSink(m_entries[entry].m_12);
    if (m_sink == 0xff) {
        m_sink = entry + 1;
        t.info(msgInvalidSink, m_sink);
    }
    if (m_source == 0xff) {
        m_source = 1;
        t.info(msgInvalidSource, 1);
    }
}

int CAudioMixer::runMixerStepSoundMode()
{
    CHBTrace t(&traceMixer);
    t.info(msgStepSoundMode);
    int ret = 0;
    for (int i = 0; i < 8; i++) {
        int found = 0;
        if (isRunning(i + 1) == 1) {
            if (m_entries[i].m_resource == m_entries[i].m_12 && m_entries[i].m_16 == 1)
                found = 1;
        }
        if (found) {
            ret = verifySoundMode(m_entries[i].m_12);
            break;
        }
    }
    t.info(msgStepSoundModeResult, ret ? msgWorking : msgNothingToDo);
    return ret;
}
