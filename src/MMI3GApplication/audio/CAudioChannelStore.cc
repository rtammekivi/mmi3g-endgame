/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAudioChannelStorage __asm__("d_09cd95a8");
extern const char msgStoreSettings[] __asm__("s_094e3584");
extern const char msgVolumeCheck[] __asm__("s_094e35b8");
extern const char msgVolumeLimited[] __asm__("s_094e35f4");
extern const char msgLimitedStored[] __asm__("s_094e3618");
extern const char msgVolumeStored[] __asm__("s_094e363c");

const char *connectionName(const int &connection) __asm__("FUN_0837627c");

class CSoundSetting {
public:
    virtual ~CSoundSetting();
    virtual void store(int feature, int source);
    int getAmpValue(int source, int feature) __asm__("FUN_08377eac");
    int isLimited(int source, int feature) __asm__("FUN_08378108");
    void setAmpValue(int source, int feature, int value) __asm__("FUN_08377dd4");
};

struct ACItem {
    unsigned short m_mask;
    char m_2[38];
};

class CAudioChannels {
public:
    void storeSettings(int ch) __asm__("FUN_08385c88");

private:
    int resourceOf(int ch) __asm__("FUN_0838533c");

    void *m_vptr;
    void *m_rpm;
    void *m_ampLC;
    void *m_sinks;
    ACItem *m_items;
    CSoundSetting *m_settings;
};

void CAudioChannels::storeSettings(int ch)
{
    CHBTrace t(&traceAudioChannelStorage);
    int conn = resourceOf(ch);
    if (t.isEnabled(64))
        t.debug(msgStoreSettings, connectionName(conn), m_items[ch].m_mask);
    if (m_items[ch].m_mask & 2) {
        int volume = m_settings->getAmpValue(conn, 0);
        if (t.isEnabled(64))
            t.debug(msgVolumeCheck, connectionName(conn), ch, volume);
        if (m_settings->isLimited(conn, 0)) {
            t.info(msgVolumeLimited);
            t.info(msgLimitedStored);
            m_settings->store(0, conn);
            m_settings->setAmpValue(conn, 0, volume);
        } else {
            t.info(msgVolumeStored);
            m_settings->store(0, conn);
        }
    }
    if (m_items[ch].m_mask & 4)
        m_settings->store(5, conn);
    if (m_items[ch].m_mask & 8)
        m_settings->store(6, conn);
    if (m_items[ch].m_mask & 16)
        m_settings->store(3, conn);
    if (m_items[ch].m_mask & 32)
        m_settings->store(4, conn);
    if (m_items[ch].m_mask & 64)
        m_settings->store(13, conn);
    m_items[ch].m_mask = 0;
}
