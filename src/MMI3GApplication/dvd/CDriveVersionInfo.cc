/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

class CDriveVersion {
public:
    CDriveVersion &operator=(const CDriveVersion &version) __asm__("FUN_08445d0c");

private:
    int m_major;
    int m_minor;
    int m_build;
    CHBString m_name;
};

class CDriveVersionInfo {
public:
    CDriveVersionInfo &operator=(const CDriveVersionInfo &info) __asm__("FUN_08445dd0");

private:
    CDriveVersion m_drive;
    CDriveVersion m_firmware;
    CDriveVersion m_loader;
    CDriveVersion m_hardware;
    CDriveVersion m_bootloader;
};

CDriveVersionInfo &CDriveVersionInfo::operator=(const CDriveVersionInfo &info)
{
    if (&info != this) {
        m_drive = info.m_drive;
        m_firmware = info.m_firmware;
        m_loader = info.m_loader;
        m_hardware = info.m_hardware;
        m_bootloader = info.m_bootloader;
    }
    return *this;
}
