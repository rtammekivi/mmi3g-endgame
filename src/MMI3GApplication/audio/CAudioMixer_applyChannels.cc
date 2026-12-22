/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
extern const char fileAudioMixer[] __asm__("s_094a4e9c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

class CAudioMixer;

class CAudioChannels {
public:
    int type() const __asm__("FUN_0836f3d8");
    void setMixer(CAudioMixer *mixer) __asm__("FUN_0836f4fc");
    void readSettings() __asm__("FUN_0836f6a0");
    void start() __asm__("FUN_0836fc58");
};

class CSoundSettings {
public:
    void setAmplifierType(int type) __asm__("FUN_08378590");
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void initialize();
    virtual void v6();
    virtual void getRange(int setting, short &minimum, short &maximum);
    virtual void v8();
    virtual short toUser(int level, int setting);
};

class CAudioNotifier {
public:
    CAudioChannels *channels() __asm__("FUN_08380620");
    void setRange(const int &setting, const short &minimum, const short &maximum) __asm__("FUN_08380e40");
};

class CAudioLevels {
public:
    void setChannels(CAudioChannels *channels) __asm__("FUN_08385174");
};

class CAudioMixer {
public:
    void applyChannels() __asm__("FUN_0837ab64");

private:
    void settingChanged(const int &source, const int &setting) __asm__("FUN_0837a6a4");

    int m_0[123];
    CAudioNotifier *m_notifier;
    int m_496;
    CAudioLevels *m_levels;
    CAudioChannels *m_channels;
    CSoundSettings *m_settings;
};

void CAudioMixer::applyChannels()
{
    m_channels = m_notifier->channels();
    if (!m_channels)
        hbAssertFailed(165, fileAudioMixer);
    m_channels->setMixer(this);
    m_levels->setChannels(m_channels);
    m_settings->setAmplifierType(m_channels->type());
    m_settings->initialize();
    m_channels->readSettings();
    short minimum = 0;
    short maximum = 0;
    m_settings->getRange(0, minimum, maximum);
    m_notifier->setRange(0, m_settings->toUser(minimum, 0), m_settings->toUser(maximum, 0));
    m_settings->getRange(5, minimum, maximum);
    m_notifier->setRange(5, m_settings->toUser(minimum, 5), m_settings->toUser(maximum, 5));
    m_settings->getRange(6, minimum, maximum);
    m_notifier->setRange(6, m_settings->toUser(minimum, 6), m_settings->toUser(maximum, 6));
    m_settings->getRange(4, minimum, maximum);
    m_notifier->setRange(4, m_settings->toUser(minimum, 4), m_settings->toUser(maximum, 4));
    m_settings->getRange(3, minimum, maximum);
    m_notifier->setRange(3, m_settings->toUser(minimum, 3), m_settings->toUser(maximum, 3));
    m_settings->getRange(7, minimum, maximum);
    m_notifier->setRange(7, m_settings->toUser(minimum, 7), m_settings->toUser(maximum, 7));
    m_settings->getRange(8, minimum, maximum);
    m_notifier->setRange(8, m_settings->toUser(minimum, 8), m_settings->toUser(maximum, 8));
    m_settings->getRange(13, minimum, maximum);
    m_notifier->setRange(13, m_settings->toUser(minimum, 13), m_settings->toUser(maximum, 13));
    m_settings->getRange(9, minimum, maximum);
    m_notifier->setRange(9, m_settings->toUser(minimum, 9), m_settings->toUser(maximum, 9));
    m_channels->start();
    settingChanged(121, 1);
    settingChanged(121, 2);
}
