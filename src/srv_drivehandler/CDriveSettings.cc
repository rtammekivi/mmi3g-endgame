/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/srv_drivehandler/hb -Isrc/srv_drivehandler */
/* asmtree-syms: _ZN14CDriveSettingsaSERKS_=0x0806834c */
#include "CSGDriveHandlerImpl.h"

class CHBStream;

CHBStream &operator<<(CHBStream &stream, const CHBString &value) __asm__("FUN_0804fe5c");
CHBStream &operator<<(CHBStream &stream, const bool &value) __asm__("FUN_0805244a");
CHBStream &operator<<(CHBStream &stream, const int &value) __asm__("FUN_08047ce2");
CHBStream &operator<<(CHBStream &stream, const unsigned &value) __asm__("FUN_08063a66");
CHBStream &operator<<(CHBStream &stream, const CDriveSettings &settings) __asm__("FUN_080683f0");

CDriveSettings &CDriveSettings::operator=(const CDriveSettings &settings)
{
    if (&settings != this) {
        m_dllPath = settings.m_dllPath;
        m_simulation = settings.m_simulation;
        m_deviceName = settings.m_deviceName;
        m_softwareVersion = settings.m_softwareVersion;
        m_softwareDate = settings.m_softwareDate;
        m_softwareTime = settings.m_softwareTime;
        m_pollingInterval = settings.m_pollingInterval;
        m_retries = settings.m_retries;
    }
    return *this;
}

CHBStream &operator<<(CHBStream &stream, const CDriveSettings &settings)
{
    stream << settings.m_dllPath;
    stream << settings.m_simulation;
    stream << settings.m_deviceName;
    stream << settings.m_softwareVersion;
    stream << settings.m_softwareDate;
    stream << settings.m_softwareTime;
    stream << settings.m_pollingInterval;
    stream << settings.m_retries;
    return stream;
}
