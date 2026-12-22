/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CNavDatabaseFlagsC1Ev=0x081cbe84 _ZTV16CNavLanguageName=0x09869f48 _ZTV18CNavSpeechLanguage=0x09869f30 _ZN16CNavLanguageNameC1ERKS_=0x081cca0c _ZN9CHBStringC1ERKS_=0x08078b38 */
#include "CNavDeviceStatusControlCtrl.h"

CNavVersionInfo &CNavVersionInfo::operator=(const CNavVersionInfo &other)
{
    if (&other != this) {
        m_0 = other.m_0;
        m_major = other.m_major;
        m_minor = other.m_minor;
        m_revision = other.m_revision;
        m_hardware = other.m_hardware;
        m_build = other.m_build;
    }
    return *this;
}

CNavDatabaseFlags::CNavDatabaseFlags() : m_available(0), m_activated(0), m_updating(0), m_error(0)
{
}

CNavDatabaseVersion &CNavDatabaseVersion::operator=(const CNavDatabaseVersion &other)
{
    if (&other != this) {
        m_region = other.m_region;
        m_version = other.m_version;
        m_state = other.m_state;
    }
    return *this;
}

CNavLanguageName::CNavLanguageName(const CNavLanguageName &other) : m_language(other.m_language), m_name(other.m_name)
{
}
