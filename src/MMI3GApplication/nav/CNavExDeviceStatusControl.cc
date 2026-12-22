/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN31CNavExDeviceStatusControlClientC1Ev=0x08e22068 _ZTV25CNavExDeviceStatusControl=0x09862de0 _ZN25CNavExDeviceStatusControlC1Ei=0x08e220b8 */
#include "CNavExDeviceStatusControl.h"

extern const CHBTraceInfo setDateTimeTrace __asm__("d_09d1085c");
extern const CHBTraceInfo setVersionInfoTrace __asm__("d_09d10850");
extern const char setVersionInfoErrorMessage[] __asm__("s_09862e44");
extern const CHBTraceInfo requestPreloadDatabaseTrace __asm__("d_09d10844");
extern const char requestPreloadDatabaseErrorMessage[] __asm__("s_09862e7c");
extern const CHBTraceInfo responseUserInterfaceLanguageTrace __asm__("d_09d1082c");
extern const char responseUserInterfaceLanguageErrorMessage[] __asm__("s_09862f0c");
extern const CHBTraceInfo responseDatabaseLanguageTrace __asm__("d_09d10814");
extern const char responseDatabaseLanguageErrorMessage[] __asm__("s_09862f9c");
extern const CHBTraceInfo responseDateTimeTrace __asm__("d_09d107e4");
extern const char responseDateTimeErrorMessage[] __asm__("s_098630a4");

CNavExDeviceStatusControl::CNavExDeviceStatusControl(int instance)
    : m_instance(instance), m_device(CNavExRemoteDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
    registerClients();
}

int CNavExDeviceStatusControl::setNav_DateTime(CNavDateTime &dateTime)
{
    CHBTrace trace(&setDateTimeTrace);
    CNavExDateTimeFunction &function = m_device->dateTime();
    dateTime.m_mask = function.mask();
    dateTime.m_year = function.year();
    dateTime.m_month = function.month();
    dateTime.m_day = function.day();
    dateTime.m_hour = function.hour();
    dateTime.m_minute = function.minute();
    dateTime.m_second = function.second();
    dateTime.m_zoneHours = function.zoneHours();
    dateTime.m_zoneMinutes = function.zoneMinutes();
    dateTime.m_dstHours = function.dstHours();
    dateTime.m_dstMinutes = function.dstMinutes();
    dateTime.m_offsetHours = function.offsetHours();
    dateTime.m_offsetMinutes = function.offsetMinutes();
    dateTime.m_source = function.source();
    return 1;
}

int CNavExDeviceStatusControl::setNav_VersionInfo(CNavSoftwareVersion &version)
{
    CHBTrace trace(&setVersionInfoTrace);
    int ok;
    {
        CMostPayload payload(m_device->versionInfo().version());
        CNavByteReader reader(payload);
        ok = version.parse(payload);
    }
    if (!ok)
        trace.info(setVersionInfoErrorMessage);
    return ok;
}

int CNavExDeviceStatusControl::requestNav_PreloadDatabase(CNavLocationCriteria &criteria, int &mode)
{
    CHBTrace trace(&requestPreloadDatabaseTrace);
    int ok;
    {
        CMostPayload payload(m_device->preloadDatabase().criteria());
        CNavByteReader reader(payload);
        ok = criteria.parse(payload);
        if (ok) {
            int value = 0;
            reader.readInt(value);
            mode = value;
        }
    }
    if (!ok)
        trace.info(requestPreloadDatabaseErrorMessage);
    return ok;
}

void CNavExDeviceStatusControl::responseNav_UserInterfaceLanguage(const CNavLanguage &language, int state)
{
    CHBTrace trace(&responseUserInterfaceLanguageTrace);
    unsigned char languageCode;
    unsigned char region;
    unsigned short variant;
    CNavExUserInterfaceLanguageFunction &function = m_device->userInterfaceLanguage();
    language.split(languageCode, region, variant);
    if (function.setLanguage(languageCode) && function.setRegion(region) && function.setVariant(variant) && function.setState(state))
        function.send();
    else
        trace.info(responseUserInterfaceLanguageErrorMessage);
}

void CNavExDeviceStatusControl::responseNav_DatabaseLanguage(const CNavLanguage &language, int state)
{
    CHBTrace trace(&responseDatabaseLanguageTrace);
    unsigned char languageCode;
    unsigned char region;
    unsigned short variant;
    CNavExDatabaseLanguageFunction &function = m_device->databaseLanguage();
    language.split(languageCode, region, variant);
    if (function.setLanguage(languageCode) && function.setRegion(region) && function.setVariant(variant) && function.setState(state))
        function.send();
    else
        trace.info(responseDatabaseLanguageErrorMessage);
}

void CNavExDeviceStatusControl::responseNav_AllDiskInfos(const CNavDiskList &disks)
{
    int count = disks.size();
    for (int i = 0; i < count; i++)
        responseNav_DiskInfo(CMostHandle(), disks, disks.at(i).id());
}

void CNavExDeviceStatusControl::responseNav_DateTime(const CNavDateTime &dateTime)
{
    CHBTrace trace(&responseDateTimeTrace);
    CNavExDateTimeFunction &function = m_device->dateTime();
    if (function.setMask(dateTime.m_mask) && function.setYear(dateTime.m_year) && function.setMonth(dateTime.m_month)
        && function.setDay(dateTime.m_day) && function.setHour(dateTime.m_hour) && function.setMinute(dateTime.m_minute)
        && function.setSecond(dateTime.m_second) && function.setZoneHours(dateTime.m_zoneHours) && function.setZoneMinutes(dateTime.m_zoneMinutes)
        && function.setDstHours(dateTime.m_dstHours) && function.setDstMinutes(dateTime.m_dstMinutes) && function.setOffsetHours(dateTime.m_offsetHours)
        && function.setOffsetMinutes(dateTime.m_offsetMinutes) && function.setSource(dateTime.m_source))
        function.send();
    else
        trace.info(responseDateTimeErrorMessage);
}
