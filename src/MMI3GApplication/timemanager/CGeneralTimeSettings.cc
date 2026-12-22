/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN17CInterfaceVersionC1Eii=0x08084d62 _ZN17CInterfaceVersionD1Ev=0x08084da2 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV24CGeneralTimeSettingsData=0x0955b304 _ZN15CPersistentDataC2EtRK17CInterfaceVersioniiPv=0x085236bc _ZN24CGeneralTimeSettingsDataC1EPv=0x08555c7c _ZN24CGeneralTimeSettingsDataD1Ev=0x08555d00 */
#include "CGeneralTimeSettings.h"

enum { DATA_GENERAL_TIME_SETTINGS = 1, DATA_ALL = 255 };
enum { ACCESS_READ_WRITE = 1, STORAGE_PERSISTENT = 3 };

extern const char s_noName[] __asm__("s_0955b338");

CGeneralTimeSettingsData::CGeneralTimeSettingsData(void *owner)
    : CPersistentData(DATA_GENERAL_TIME_SETTINGS, CInterfaceVersion(3, 0), ACCESS_READ_WRITE, STORAGE_PERSISTENT, owner),
      m_timeSource(0), m_timezone(0), m_timezoneName(s_noName), m_timezoneOffset(0), m_daylightsaving(0),
      m_userOffset(0), m_format(0)
{
}

CGeneralTimeSettingsData &CGeneralTimeSettingsData::operator=(const CGeneralTimeSettingsData &other)
{
    CPersistentData::operator=(other);
    m_timeSource = other.m_timeSource;
    m_timezone = other.m_timezone;
    m_timezoneName = other.m_timezoneName;
    m_timezoneOffset = other.m_timezoneOffset;
    m_daylightsaving = other.m_daylightsaving;
    m_userOffset = other.m_userOffset;
    m_format = other.m_format;
    return *this;
}

void CGeneralTimeSettings::onData(const unsigned char &id, const CInterfaceVersion &version, CHBDataStream *data)
{
    if (id == m_data.id()) {
        if (m_data.accepts(id, version)) {
            *data >> m_data;
            if (m_listener)
                m_listener->onDataSetGeneralTimeSettings_3_0Changed();
        } else if (version.major() == 0 && version.minor() == 0 && data->size() == 0) {
            m_data = CGeneralTimeSettingsData(this);
            if (m_listener)
                m_listener->onDataSetGeneralTimeSettings_3_0Changed();
        }
    }
    if (id == 0 && version.major() == 0 && version.minor() == 0 && m_listener)
        m_listener->onNoData();
    if (m_listener)
        m_listener->onData(id, version, data);
    if (id == DATA_ALL && version.major() == 0 && version.minor() == 0 && m_listener)
        m_listener->onAllData();
}
