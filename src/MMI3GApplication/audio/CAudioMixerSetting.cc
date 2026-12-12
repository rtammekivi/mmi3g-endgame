/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum { TRACE_ERROR = 2 };

extern const CHBTraceInfo traceCAudioMixer __asm__("d_09cd94f0");
extern const char msgIncInvalid[] __asm__("s_094a62dc");
extern const char msgSetInvalid[] __asm__("s_094a6338");
extern const CHBTraceInfo traceVolume __asm__("d_09cd94d8");
extern const char msgLimitMin[] __asm__("s_094a6108");
extern const char msgLimitMax[] __asm__("s_094a6130");
extern const char msgImplicitDemute[] __asm__("s_094a6238");
extern const char msgSetBreakAPS[] __asm__("s_094a6314");
extern const char msgIncInvalidOC[] __asm__("s_094a60c0");
extern const char msgIncNotHandled[] __asm__("s_094a60e4");
extern const char msgIncOC[] __asm__("s_094a6158");
extern const char msgIncValue[] __asm__("s_094a618c");
extern const char msgIncOld[] __asm__("s_094a61b8");
extern const char msgIncNew[] __asm__("s_094a61f0");
extern const char msgIncAPSMin[] __asm__("s_094a6260");
extern const char msgIncAPSMax[] __asm__("s_094a628c");
extern const char msgIncBreakAPS[] __asm__("s_094a62b8");
extern const char msgSettingPending[] __asm__("s_094a5f5c");
extern const char msgNotAudible[] __asm__("s_094a5fa8");
extern const char msgVolumeLocked[] __asm__("s_094a601c");
extern const char msgIncLocked[] __asm__("s_094a604c");
extern const char msgLockInvalid[] __asm__("s_094a6084");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");
void traceErrorf(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079a2c");
void traceNotice(CHBTrace *trace, const char *fmt, ...) __asm__("FUN_08079ae4");

class CAmpLC {
public:
    void sendTriggerMixer() __asm__("FUN_08382208");
    void sendMixerReady() __asm__("FUN_08382278");
};

class CAudioTable {
public:
    int isMuted(unsigned index) __asm__("FUN_0837d5a8");
    int getVolLockFlag(unsigned index) __asm__("FUN_0837d520");
};

class CAudioChannels {
public:
    unsigned char sinkOf(int conn) __asm__("FUN_083856e0");
    int volumeChannel(unsigned char sink) __asm__("FUN_08385734");
    int state(unsigned char sink) __asm__("FUN_08385710");
    void setVolume(unsigned char sink, int volume) __asm__("FUN_0838575a");
    int request(int kind, unsigned char sink) __asm__("FUN_08385290");
};

class CMixerFsm {
public:
    int request(const int &event) __asm__("FUN_0837dc20");
    void confirm(const int &event) __asm__("FUN_0837ee68");
};

class CAudioNotifier {
public:
    void notify(const int &conn, const int &feature, const short &value) __asm__("FUN_08380d10");
};

class CAudioSettings {
public:
    void set(int conn, int feature, short value) __asm__("FUN_08378048");
    int volumeOf(int conn, int kind) __asm__("FUN_08377eac");
    int get(int conn, int feature) __asm__("FUN_083780a8");
    int isAPS(int conn, int feature) __asm__("FUN_08377d28");
    virtual void v0();
    virtual void v1();
    virtual void changed(int feature, int conn);
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual int volume(short channel, int kind);
};

class CAudioMixer {
public:
    void incSetting(const int &conn, const int &mode, const short &value, const int &extra) __asm__("FUN_0837b558");
    void setSetting(const int &conn, const int &feature, const short &value) __asm__("FUN_0837b7c8");
    void incVolume(const int &conn, const short &value, const int &extra) __asm__("FUN_0837b230");
    void incFeature(const int &conn, const int &feature, const short &value) __asm__("FUN_0837af8c");
    void setVolume(const int &conn, const short &value) __asm__("FUN_0837b604");
    void setFeature(const int &conn, const int &feature, const short &value) __asm__("FUN_0837aeb0");
    int needsUpdate(const int &conn) __asm__("FUN_08379694");
    int verifySoundMode(const int &conn) __asm__("FUN_08379ef0");
    void settingChanged(const int &conn, const int &feature) __asm__("FUN_0837a6a4");
    int stopAPS(int conn) __asm__("FUN_08378dd4");
    int volumeLocked(int conn, short value) __asm__("FUN_0837b130");
    void setAudioSettings(const int &conn, const unsigned char &sink, const int &feature, const short &value) __asm__("FUN_0837a9e4");

private:
    char m_0[0x1d8];
    int m_state;
    int m_1dc;
    int m_aps;
    int m_1e4;
    CAudioTable *m_table;
    CAudioNotifier *m_notifier;
    CMixerFsm *m_fsm;
    CAudioChannels *m_channels;
    CAmpLC *m_ampLC;
    CAudioSettings *m_settings;
};

void CAudioMixer::incSetting(const int &conn, const int &mode, const short &value, const int &extra)
{
    CHBTrace trace(&traceCAudioMixer);
    switch (mode) {
    case 0:
        incVolume(conn, value, extra);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        incFeature(conn, mode, value);
        break;
    default:
        if (trace.isEnabled(TRACE_ERROR))
            traceErrorf(&trace, msgIncInvalid, connectionName(conn));
        break;
    }
}

void CAudioMixer::setSetting(const int &conn, const int &feature, const short &value)
{
    CHBTrace trace(&traceCAudioMixer);
    switch (feature) {
    case 0:
        setVolume(conn, value);
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 13:
        setFeature(conn, feature, value);
        break;
    case 1:
    case 2:
        m_settings->set(conn, feature, (unsigned char)value);
        m_settings->changed(feature, conn);
        m_ampLC->sendTriggerMixer();
        settingChanged(conn, feature);
        break;
    case 21:
    case 22:
        m_settings->set(conn, feature, (unsigned char)value);
        m_settings->changed(feature, conn);
        settingChanged(conn, feature);
        break;
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 20:
    case 35:
        m_settings->set(conn, feature, (unsigned char)value);
        m_settings->changed(feature, conn);
        if (needsUpdate(conn))
            verifySoundMode(conn);
        settingChanged(conn, feature);
        break;
    default:
        if (trace.isEnabled(TRACE_ERROR))
            traceErrorf(&trace, msgSetInvalid, connectionName(conn));
        break;
    }
}

void CAudioMixer::setVolume(const int &conn, const short &value)
{
    CHBTrace trace(&traceVolume);
    unsigned char sink = m_channels->sinkOf(conn);
    char vol = value;
    int lmin = m_settings->get(conn, 24);
    int lmax = m_settings->get(conn, 25);
    if (lmin > vol) {
        trace.info(msgLimitMin);
        vol = lmin;
    } else if (lmax < vol) {
        trace.info(msgLimitMax);
        vol = lmax;
    }
    if (m_table->isMuted(conn) && (m_state == 1 && vol > 0) != 0 && m_fsm->request(2) == 5) {
        m_settings->set(conn, 0, (unsigned char)vol);
        m_fsm->confirm(2);
        m_state = 4;
        trace.info(msgImplicitDemute);
        m_ampLC->sendMixerReady();
    } else if (m_settings->isAPS(conn, 1) && m_fsm->request(7) == 5) {
        m_settings->set(conn, 0, (unsigned char)vol);
        m_fsm->confirm(7);
        trace.info(msgSetBreakAPS);
        m_ampLC->sendMixerReady();
    } else if (stopAPS(conn)) {
        m_aps = 0;
    }
    setAudioSettings(conn, sink, 0, (unsigned char)vol);
}

void CAudioMixer::incVolume(const int &conn, const short &value, const int &extra)
{
    CHBTrace trace(&traceVolume);
    int newVal = 0;
    unsigned char old = m_settings->get(conn, 0);
    unsigned char sink = m_channels->sinkOf(conn);
    if (volumeLocked(conn, value))
        return;
    if (m_table->isMuted(conn) && m_state == 1 && value > 0) {
        old = 0;
    } else if (stopAPS(conn)) {
        old = m_settings->volume(m_channels->volumeChannel(sink), 0);
        m_aps = 0;
    }
    switch (extra) {
    case 2:
        newVal = (short)(value + old);
        break;
    case 0:
        trace.error(msgIncInvalidOC);
        newVal = (short)(value + old);
        break;
    default:
        trace.error(msgIncNotHandled);
        break;
    }
    int lmin = m_settings->get(conn, 24);
    int lmax = m_settings->get(conn, 25);
    if (lmin > newVal) {
        trace.info(msgLimitMin);
        newVal = lmin;
    } else if (lmax < newVal) {
        trace.info(msgLimitMax);
        newVal = lmax;
    }
    trace.info(msgIncOC, extra);
    trace.info(msgIncValue, value);
    trace.info(msgIncOld, old);
    trace.info(msgIncNew, newVal);
    if (m_table->isMuted(conn) && m_state == 1 && value > 0 && m_fsm->request(2) == 5) {
        m_settings->set(conn, 0, (unsigned char)newVal);
        m_fsm->confirm(2);
        m_state = 4;
        trace.info(msgImplicitDemute);
        m_ampLC->sendMixerReady();
    } else if (m_settings->isAPS(conn, 1) && m_fsm->request(7) == 5) {
        newVal = (short)(value + m_settings->volume(m_channels->volumeChannel(sink), 0));
        if (lmin > newVal) {
            trace.info(msgIncAPSMin);
            newVal = lmin;
        } else if (lmax < newVal) {
            trace.info(msgIncAPSMax);
            newVal = lmax;
        }
        m_settings->set(conn, 0, (unsigned char)newVal);
        m_fsm->confirm(7);
        trace.info(msgIncBreakAPS);
        m_ampLC->sendMixerReady();
    }
    setAudioSettings(conn, sink, 0, (unsigned char)newVal);
}

void CAudioMixer::setAudioSettings(const int &conn, const unsigned char &sink, const int &feature, const short &value)
{
    CHBTrace trace(&traceCAudioMixer);
    switch (m_channels->state(sink)) {
    case 6: {
        m_settings->set(conn, feature, value);
        char s = sink;
        if (s != 0) {
            if (feature == 0)
                m_channels->setVolume(s, m_settings->volumeOf(conn, 0));
            m_channels->request(14, sink);
        }
        settingChanged(conn, feature);
        break;
    }
    case 9:
        trace.warning(msgSettingPending);
        m_settings->set(conn, feature, value);
        if (feature == 0)
            m_channels->setVolume(sink, m_settings->volumeOf(conn, 0));
        settingChanged(conn, feature);
        break;
    default:
        trace.warning(msgNotAudible);
        if (feature != 0) {
            m_settings->set(conn, feature, value);
            m_settings->changed(feature, conn);
            unsigned char s = sink;
            if (s != 0)
                m_channels->request(7, s);
        }
        settingChanged(conn, feature);
        break;
    }
}

int CAudioMixer::volumeLocked(int conn, short value)
{
    CHBTrace trace(&traceVolume);
    int locked = 0;
    if (m_fsm->request(8) == 5) {
        switch (m_table->getVolLockFlag(conn)) {
        case 0:
            break;
        case 1:
            locked = 1;
            if (trace.isEnabled(32))
                traceNotice(&trace, msgVolumeLocked, connectionName(conn));
            break;
        case 2:
            if (value > 0) {
                locked = 1;
                if (trace.isEnabled(32))
                    traceNotice(&trace, msgIncLocked, connectionName(conn));
            }
            break;
        default:
            trace.error(msgLockInvalid, connectionName(conn));
            break;
        }
    }
    return locked;
}

int CAudioMixer::stopAPS(int conn)
{
    switch (conn) {
    case 116:
    case 122:
    case 128:
    case 129:
    case 130:
    case 131:
    case 221:
    case 224:
    case 225:
    case 226:
    case 227:
    case 233:
        return 1;
    default:
        return 0;
    }
}

int CAudioMixer::needsUpdate(const int &conn)
{
    unsigned char sink = m_channels->sinkOf(conn);
    switch (m_channels->state(sink)) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
        return 1;
    default:
        return 0;
    }
}

void CAudioMixer::settingChanged(const int &conn, const int &feature)
{
    CHBTrace trace(&traceCAudioMixer);
    if (m_settings->isAPS(conn, feature)) {
        int v = m_settings->get(conn, feature);
        short value = v;
        switch (feature) {
        case 0:
        case 3:
        case 4:
        case 5:
        case 6:
            m_notifier->notify(conn, feature, value);
            break;
        case 1:
        case 2:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 20:
        case 21:
        case 22:
        case 35:
            m_notifier->notify(conn, feature, value);
            break;
        }
    }
}

void CAudioMixer::setFeature(const int &conn, const int &feature, const short &value)
{
    unsigned char sink = m_channels->sinkOf(conn);
    short v = value;
    setAudioSettings(conn, sink, feature, v);
}

void CAudioMixer::incFeature(const int &conn, const int &feature, const short &value)
{
    unsigned char old = m_settings->get(conn, feature);
    unsigned char sink = m_channels->sinkOf(conn);
    short n = old + value;
    if (n < 0)
        n = 0;
    else if (n > 255)
        n = 255;
    setAudioSettings(conn, sink, feature, (unsigned char)n);
}
