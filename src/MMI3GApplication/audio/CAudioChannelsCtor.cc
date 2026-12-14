/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14CAudioChannelsC1EP6CAmpLCPvS2_=0x08384ecc _ZN14CAudioChannelsD1Ev=0x08385014 _ZN14CAudioChannelsD0Ev=0x083850c0 _ZTV14CAudioChannels=0x094e2d74 _ZN11ACChannelsID2Ev=0x0838394c _ZTV11ACChannelsI=0x094e3a1c _ZN6ACItemC1Ev=0x08384e78 _ZN6ACSinkC1Ei=0x083844b4 _ZN13CSoundSettingC1Eh=0x08377088 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceChannelsCtor __asm__("d_09cd95b4");
extern const char msgNoAmpLC[] __asm__("s_094e2f50");

class CAmpLC {
public:
    int amplifierIndex() __asm__("FUN_0836f3d8");
};

void *operator new(unsigned n) throw();
void *operator new[](unsigned n) throw();

void rpmSetChannels(void *rpm, void *channels) __asm__("FUN_083876d8");

struct ACItem {
    ACItem();
    ~ACItem() {}
    char m_0[40];
};

class ACSink {
public:
    ACSink(int id);
    virtual ~ACSink();
    char m_4[0xbc];
};

class CSoundSetting {
public:
    CSoundSetting(unsigned char amplifier);
    virtual ~CSoundSetting();
    char m_4[0x3f8];
};

class ACChannelsI {
public:
    virtual ~ACChannelsI();
};

class CAudioChannels;
extern CAudioChannels *g_channels __asm__("d_09a376fc");
extern CAudioChannels *g_channels2 __asm__("d_09a36b78");
extern void *g_channelsArg __asm__("d_09a3353c");

class CAudioChannels : public ACChannelsI {
public:
    CAudioChannels(CAmpLC *ampLC, void *rpm, void *arg);
    virtual ~CAudioChannels();

private:
    void *m_rpm;
    CAmpLC *m_ampLC;
    ACSink **m_sinks;
    ACItem *m_items;
    CSoundSetting *m_settings;
    void *m_arg;
    unsigned short m_28;
};

CAudioChannels::CAudioChannels(CAmpLC *ampLC, void *rpm, void *arg)
    : m_rpm(rpm), m_ampLC(ampLC), m_sinks(0), m_items(new ACItem[13]), m_settings(0), m_arg(arg), m_28(0)
{
    CHBTrace t(&traceChannelsCtor);
    if (m_rpm)
        rpmSetChannels(m_rpm, this);
    g_channels = this;
    m_sinks = new ACSink *[13];
    m_sinks[0] = 0;
    if (m_sinks)
        for (int i = 1; i <= 12; i++)
            m_sinks[i] = new ACSink(i);
    g_channels2 = this;
    g_channelsArg = m_arg;
    unsigned char amplifier = 0;
    if (m_ampLC)
        amplifier = m_ampLC->amplifierIndex();
    else
        t.error(msgNoAmpLC);
    m_settings = new CSoundSetting(amplifier);
}

CAudioChannels::~CAudioChannels()
{
    for (int i = 1; i <= 12; i++)
        delete m_sinks[i];
    delete[] m_sinks;
    delete[] m_items;
    delete m_settings;
    if (m_rpm)
        rpmSetChannels(m_rpm, 0);
    m_rpm = 0;
    m_ampLC = 0;
    g_channels2 = 0;
    g_channels = 0;
}
