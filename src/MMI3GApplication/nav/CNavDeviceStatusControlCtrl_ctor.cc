/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV27CNavDeviceStatusControlCtrl=0x0940b194 _ZN27CNavDeviceStatusControlCtrlC1Ei=0x081bb970 _ZN9CHBObjectC2Ev=0x08075388 _ZN23CMostNotificationClientC2Ev=0x08c55ea4 _ZN16CMostEventClientC2Ev=0x08182f60 _ZN26CSNCNavStatusControlClientC2Ev=0x081cd2dc _ZN25CNavExDeviceStatusControlC1Ei=0x08e220b8 _ZN15CNavVersionInfoC1Ev=0x081cbdac _ZN15CNavVersionInfoD1Ev=0x081cbdd8 _ZN19CNavSpeechLanguagesC1Ei=0x08e3b8ac _ZN19CNavSpeechLanguagesD1Ev=0x08e3bbe4 _ZN17CNavCharacterSetsC1Ev=0x08e3f498 _ZN17CNavCharacterSetsD1Ev=0x08e3f468 _ZN17CNavMetricSystemsC1Ev=0x08e38b28 _ZN17CNavMetricSystemsD1Ev=0x08e38b08 _ZN12CNavDateTimeC1Ev=0x08e3e8a4 _ZN12CNavDateTimeD1Ev=0x08e3e908 _ZN18CNavSpeechLanguageC1Ev=0x08e3bfb4 _ZN18CNavSpeechLanguageD1Ev=0x08e3c004 _ZN15CHBLogdevStreamC1Ei=0x08defe44 _ZN15CHBLogdevStreamD1Ev=0x08defea8 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavDeviceStatusControlCtrl.h"

extern const char proxyName[] __asm__("s_0940b3f4");
extern const char emptyText[] __asm__("d_0940b408");
extern const unsigned notificationUpdateIds[] __asm__("d_0940b21c");
extern const unsigned responseUpdateIds[] __asm__("d_0940b1f4");

CNavDeviceStatusControlCtrl::CNavDeviceStatusControlCtrl(int instance)
    : m_160(0), m_fblock(getNavigationFblock(instance, this, 0)), m_proxy(getCSNCNavStatusControlProxy(proxyName)), m_device(instance)
{
    CDatabaseStateProperty &databaseState = m_fblock->databaseState();
    if (databaseState.setState(0))
        databaseState.send();
    {
        CNavVersionProperty &version = m_fblock->version();
        CNavVersionInfo info;
        const CNavBuildInfo &build = info.m_build;
        version.setHardware(info.m_hardware);
        version.setMinor(info.m_minor);
        version.setRevision(info.m_revision);
        version.setMajor(info.m_major);
        version.setBuild(build.m_build);
        version.setDatabase(build.m_database);
        version.setBuildDate(build.m_buildDate);
        if (version.setDatabaseDate(build.m_databaseDate))
            version.send();
    }
    {
        CNavSpeechLanguages languages(16);
        m_device.responseNav_DatabaseAvailableLanguages(languages);
        m_device.responseNav_UserInterfaceAvailableLanguages(languages);
    }
    m_device.responseNav_AvailableCharacterSets(CNavCharacterSets());
    m_device.responseNav_AvailableMetricSystems(CNavMetricSystems());
    CDaylightSavingProperty &daylightSaving = m_fblock->daylightSaving();
    if (daylightSaving.setActive(1))
        daylightSaving.send();
    CTimeZoneProperty &timeZone = m_fblock->timeZone();
    if (timeZone.setActive(1))
        timeZone.send();
    m_device.responseNav_DateTime(CNavDateTime());
    {
        CNavSpeechLanguage language;
        m_device.responseNav_UserInterfaceLanguage(language, 255);
        m_device.responseNav_DatabaseLanguage(language, 255);
    }
    {
        CDatabaseInfoProperty &databaseInfo = m_fblock->databaseInfo();
        CHBLogdevStream text(16);
        CHBString empty(emptyText);
        text.reset(0);
        text.append(empty);
        if (databaseInfo.setState(0))
            databaseInfo.setText(text);
    }
    for (int i = 0; i < 11; i++)
        m_proxy->registerUpdate(notificationUpdateIds[i], this);
    for (int i = 0; i < 10; i++)
        m_proxy->registerUpdate(responseUpdateIds[i], this);
}
