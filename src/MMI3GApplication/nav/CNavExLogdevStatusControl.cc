/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN12CMostPayloadC1ERKS_=0x0807d454 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN14CNavByteReaderC1ERK12CMostPayload=0x08df0cd0 _ZN14CNavByteReaderD1Ev=0x08df0cec _ZN11CMostHandleC1Ev=0x08defd08 _ZN11CMostHandleD1Ev=0x08defd54 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN18CNavSegmentIdValueC1Ev=0x081b030c _ZN18CNavSegmentIdValueD1Ev=0x081b0388 _ZN20CNavDeviationRequestC1Ev=0x08e3ddb4 _ZN20CNavDeviationRequestD1Ev=0x08e3ddd0 _ZN17CNavDeviationListC1Ev=0x08e3ecec _ZN17CNavDeviationListD1Ev=0x08e3ed6c hbEmptyString=0x09a31390 _ZN31CNavExLogdevStatusControlClientC1Ev=0x08e2a500 _ZTV25CNavExLogdevStatusControl=0x09865ca4 _ZN25CNavExLogdevStatusControlC1Ei=0x08e2a550 */
#include "CNavExLogdevStatusControl.h"

extern const CHBTraceInfo setUserInterfaceLanguageTrace __asm__("d_09d10c80");
extern const char setUserInterfaceLanguageErrorMessage[] __asm__("s_09865d24");
extern const CHBTraceInfo setDatabaseLanguageTrace __asm__("d_09d10c74");
extern const CHBTraceInfo setDateTimeTrace __asm__("d_09d10c2c");
extern const char setDateTimeErrorMessage[] __asm__("s_09865e9c");
extern const CHBTraceInfo setVersionInfoTrace __asm__("d_09d10c14");
extern const char setVersionInfoErrorMessage[] __asm__("s_09865f10");
extern const CHBTraceInfo requestPreloadDatabaseTrace __asm__("d_09d10c20");
extern const char requestPreloadDatabaseErrorMessage[] __asm__("s_09865ed0");
extern const CHBTraceInfo requestDiagnosisStartTrace __asm__("d_09d10c08");
extern const CHBTraceInfo responseUserInterfaceLanguageTrace __asm__("d_09d10bf0");
extern const CHBTraceInfo responseDiskInfoTrace __asm__("d_09d10bb4");
extern const char responseDiskInfoErrorMessage[] __asm__("s_09866074");
extern const char responseChangedDiskInfoMessage0[] __asm__("s_098660ac");
extern const CHBTraceInfo responseDateTimeTrace __asm__("d_09d10ba8");
extern const CHBTraceInfo responseVersionInfoTrace __asm__("d_09d10b9c");
extern const char responseVersionInfoErrorMessage[] __asm__("s_098660e8");
extern const CHBTraceInfo responseDatabaseLanguageTrace __asm__("d_09d10bd8");

CNavExLogdevStatusControl::CNavExLogdevStatusControl(int instance)
    : m_instance(instance), m_device(CNavExLogicalDevice::create(instance, &m_client, 0)), m_buffer(2048)
{
}

void CNavExLogdevStatusControl::setNav_UserInterfaceLanguage(const CNavLanguage &language)
{
    CHBTrace trace(&setUserInterfaceLanguageTrace);
    unsigned char languageCode;
    unsigned char region;
    unsigned short variant;
    CNavExUserInterfaceLanguageLogdevFunction &function = m_device->userInterfaceLanguage();
    language.split(languageCode, region, variant);
    if (function.setLanguage(languageCode) && function.setLanguage(languageCode) && function.setRegion(region) && function.setVariant(variant))
        function.sendRequest();
    else
        trace.info(setUserInterfaceLanguageErrorMessage);
}

void CNavExLogdevStatusControl::setNav_DatabaseLanguage(const CNavLanguage &language)
{
    CHBTrace trace(&setDatabaseLanguageTrace);
    unsigned char languageCode;
    unsigned char region;
    unsigned short variant;
    CNavExDatabaseLanguageLogdevFunction &function = m_device->databaseLanguage();
    language.split(languageCode, region, variant);
    if (function.setLanguage(languageCode) && function.setRegion(region) && function.setVariant(variant))
        function.sendRequest();
    else
        trace.info(setUserInterfaceLanguageErrorMessage);
}

void CNavExLogdevStatusControl::setNav_DateTime(const CNavDateTime &dateTime)
{
    CHBTrace trace(&setDateTimeTrace);
    CNavExDateTimeLogdevFunction &function = m_device->dateTime();
    if (function.setMask(dateTime.m_mask) && function.setYear(dateTime.m_year) && function.setMonth(dateTime.m_month)
        && function.setDay(dateTime.m_day) && function.setHour(dateTime.m_hour) && function.setMinute(dateTime.m_minute)
        && function.setSecond(dateTime.m_second) && function.setZoneHours(dateTime.m_zoneHours) && function.setZoneMinutes(dateTime.m_zoneMinutes)
        && function.setDstHours(dateTime.m_dstHours) && function.setDstMinutes(dateTime.m_dstMinutes) && function.setOffsetHours(dateTime.m_offsetHours)
        && function.setOffsetMinutes(dateTime.m_offsetMinutes) && function.setSource(dateTime.m_source)) {
        function.prepare();
        function.sendRequest();
    } else {
        trace.info(setDateTimeErrorMessage);
    }
}

void CNavExLogdevStatusControl::setNav_VersionInfo(const CNavVersionSet &versions)
{
    CHBTrace trace(&setVersionInfoTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = versions.m_software.write(buffer);
    if (ok) {
        CNavExVersionInfoLogdevFunction &function = m_device->versionInfo();
        ok = versions.m_database.write(buffer);
        if (ok)
            ok = function.setVersions(buffer);
        if (ok)
            ok = function.prepare();
        if (ok)
            function.sendRequest();
    }
    if (!ok)
        trace.info(setVersionInfoErrorMessage);
}

void CNavExLogdevStatusControl::requestNav_PreloadDatabase(const CNavWritable &criteria, int mode)
{
    CHBTrace trace(&requestPreloadDatabaseTrace);
    CNavDataBuffer &buffer = m_buffer;
    buffer.reset(0);
    int ok = criteria.write(buffer);
    if (ok) {
        CNavExPreloadDatabaseLogdevFunction &function = m_device->preloadDatabase();
        buffer.writeInt(mode);
        ok = function.setCriteria(buffer);
        if (ok)
            ok = function.prepare();
        if (ok)
            function.sendRequest();
    }
    if (!ok)
        trace.info(requestPreloadDatabaseErrorMessage);
}

unsigned short CNavExLogdevStatusControl::requestNav_DiagnosisStart(unsigned short &session, const CHBString &command)
{
    CHBTrace trace(&requestDiagnosisStartTrace);
    session = 0;
    CNavExDiagnosisLogdevFunction &function = m_device->diagnosis();
    unsigned id = function.createSession();
    if (function.setCommand(id, command)) {
        session = id;
        function.sendAck(id);
    }
    return session;
}

int CNavExLogdevStatusControl::responseNav_UserInterfaceLanguage(CNavLanguage &language, unsigned char &state)
{
    CHBTrace trace(&responseUserInterfaceLanguageTrace);
    state = 0;
    CNavExUserInterfaceLanguageLogdevFunction &function = m_device->userInterfaceLanguage();
    language.set(function.language().value(), function.region().value(), function.variant().shortValue());
    state = function.state().value();
    return 1;
}

int CNavExLogdevStatusControl::responseNav_DiskInfo(CNavDiskList &disks)
{
    int ok = 0;
    CHBTrace trace(&responseDiskInfoTrace);
    CNavExDiskInfoLogdevFunction &function = m_device->diskInfo();
    unsigned char id = function.id().value();
    {
        CMostPayload payload(function.text().payload());
        CNavDataBuffer text(0);
        text.assignPayload(payload);
        ok = disks.update(id, text);
    }
    if (!ok)
        trace.info(responseDiskInfoErrorMessage);
    return ok;
}

int CNavExLogdevStatusControl::responseNav_ChangedDiskInfo(CNavDiskList &disks, int &changedId)
{
    int ok = 0;
    CHBTrace trace(&responseDiskInfoTrace);
    changedId = 0;
    CNavExDiskInfoLogdevFunction &function = m_device->diskInfo();
    unsigned char id = function.id().value();
    changedId = id;
    {
        CMostPayload payload(function.text().payload());
        CNavDataBuffer text(0);
        text.assignPayload(payload);
        ok = disks.update(id, text);
    }
    if (!ok)
        trace.info(responseChangedDiskInfoMessage0);
    return ok;
}

int CNavExLogdevStatusControl::responseNav_DateTime(CNavDateTime &dateTime)
{
    CHBTrace trace(&responseDateTimeTrace);
    CNavExDateTimeLogdevFunction &function = m_device->dateTime();
    dateTime.m_mask = function.mask().shortValue();
    dateTime.m_year = function.year().shortValue();
    dateTime.m_month = function.month().value();
    dateTime.m_day = function.day().value();
    dateTime.m_hour = function.hour().value();
    dateTime.m_minute = function.minute().value();
    dateTime.m_second = function.second().value();
    dateTime.m_zoneHours = function.zoneHours().signedValue();
    dateTime.m_zoneMinutes = function.zoneMinutes().signedValue();
    dateTime.m_dstHours = function.dstHours().signedValue();
    dateTime.m_dstMinutes = function.dstMinutes().signedValue();
    dateTime.m_offsetHours = function.offsetHours().signedValue();
    dateTime.m_offsetMinutes = function.offsetMinutes().signedValue();
    dateTime.m_source = function.source().value();
    return 1;
}

int CNavExLogdevStatusControl::responseNav_VersionInfo(CNavSoftwareVersion &version)
{
    int ok = 0;
    CHBTrace trace(&responseVersionInfoTrace);
    m_buffer.reset(0);
    CNavExVersionInfoLogdevFunction &function = m_device->versionInfo();
    {
        CMostPayload payload(function.versions().payload());
        ok = version.parse(payload);
    }
    if (!ok)
        trace.info(responseVersionInfoErrorMessage);
    return ok;
}

int CNavExLogdevStatusControl::responseNav_DatabaseLanguage(CNavLanguage &language, unsigned char &state)
{
    CHBTrace trace(&responseDatabaseLanguageTrace);
    state = 0;
    CNavExDatabaseLanguageLogdevFunction &function = m_device->databaseLanguage();
    language.set(function.language().value(), function.region().value(), function.variant().shortValue());
    state = function.state().value();
    return 1;
}
