/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringC1ERK9CHBString=0x08609b1c _ZN11CSwdlStringC1ERKS_=0x08609b84 _ZN11CSwdlStringC1Ev=0x08609ac0 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN16CASWDLSvmHistoryC1Ev=086c5ddc _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9CSwdlLockC1EP10CSwdlMutex=0x086eb0e4 _ZN9CSwdlLockD1Ev=0x086eb108 */
#include "CACtrlSoftwareDownload.h"
#include "CSwdlDataTarget.h"

extern const CHBTraceInfo traceSaveSvm __asm__("d_09ce42c8");
extern const CHBTraceInfo traceZeros __asm__("d_09ce4154");
extern const CHBTraceInfo traceTime __asm__("d_09ce3d7c");
extern const CHBTraceInfo traceEndTime __asm__("d_09ce3d70");
extern const CHBTraceInfo traceDelay __asm__("d_09ce4148");
extern const CHBTraceInfo traceLanguage __asm__("d_09ce4160");
extern const CHBTraceInfo traceRegion __asm__("d_09ce41fc");
extern const char sFile[] __asm__("s_095b7760");
extern const char sSVMVersionsAreNotSavedAsWe[] __asm__("s_095b78fc");
extern const char sHexPrefix[] __asm__("s_095b782c");
extern const char sText[] __asm__("s_095b7830");
extern const char sNewLine[] __asm__("s_095b7860");
extern const char sLineFeed[] __asm__("s_095b7864");
extern const char sDefaultTime[] __asm__("s_095b7930");
extern const char sTimeFormat[] __asm__("s_095b7944");
extern const char sText2[] __asm__("s_095b79f8");
extern const char sText3[] __asm__("s_095b79fc");
extern const char sDelayDownloadAvailable[] __asm__("s_095b7a00");
extern const char sTrue[] __asm__("s_095b79cc");
extern const char sEnglishuk[] __asm__("s_095b7894");
extern const char sGerman[] __asm__("s_095b78a0");
extern const char sFrench[] __asm__("s_095b78a8");
extern const char sItalian[] __asm__("s_095b78b0");
extern const char sSpanish[] __asm__("s_095b78b8");
extern const char sDutch[] __asm__("s_095b78c0");
extern const char sEnglishus[] __asm__("s_095b78c8");
extern const char sSwiss[] __asm__("s_095b78d4");
extern const char sJapanese[] __asm__("s_095b78dc");
extern const char sChinese[] __asm__("s_095b78e8");
extern const char sFrenchcan[] __asm__("s_095b78f0");
extern const char sEurope[] __asm__("s_095b7998");
extern const char sUSA[] __asm__("s_095b79a0");
extern const char sJapan[] __asm__("s_095b79a4");
extern const char sChina[] __asm__("s_095b79ac");
extern const char sKorea[] __asm__("s_095b79b4");
extern const char sRoW[] __asm__("s_095b79bc");
extern const char sUnknown[] __asm__("s_095b79c0");
extern const char sText4[] __asm__("s_095b7880");

struct CSwdlCalendarTime {
    int m_second;
    int m_minute;
    int m_hour;
    int m_day;
    int m_month;
    int m_year;
};

struct CSwdlClockTime {
    long m_seconds;
    long m_nanoseconds;
};

int currentTime(CSwdlClockTime *time) __asm__("FUN_08555bec");
CSwdlCalendarTime *localTime(const CSwdlClockTime *time) __asm__("FUN_0804b7b0");
int compareText(const char *a, const char *b, unsigned size) __asm__("FUN_0804b44c");

int CASWDownloadCtrlDataContainer::setSvmVersion(const CSwdlString &version)
{
    CHBTrace trace(&traceSaveSvm);
    CSwdlLock lock(&containerMutex);
    if (!m_svmHistory)
        m_svmHistory = new CASWDLSvmHistory;
    if (!m_svmHistory)
        hbAssertFailed(5659, sFile);
    if (m_isShuttingDown) {
        CSwdlString text(sSVMVersionsAreNotSavedAsWe);
        trace.error(text.c_str());
        m_svmHistory->add(text);
        m_svmHistory->save();
        return 0;
    }
    return m_svmHistory->set(version);
}

int CASWDownloadCtrlDataContainer::svmState()
{
    CSwdlLock lock(&containerMutex);
    if (!m_svmHistory)
        m_svmHistory = new CASWDLSvmHistory;
    if (!m_svmHistory)
        hbAssertFailed(5681, sFile);
    return m_svmHistory->state();
}

CSwdlString CASWDownloadCtrlDataContainer::withoutLeadingZeros(const CSwdlString &number) const
{
    CHBTrace trace(&traceZeros);
    CSwdlLock lock(&containerMutex);
    int start = number.startsWith(CSwdlString(sHexPrefix)) ? 2 : 0;
    CSwdlString result(number);
    while ((unsigned)result.length() > (unsigned)(start + 1) && result.charAt(start) == '0')
        result = (start == 2 ? CSwdlString(sHexPrefix) : CSwdlString(sText)) + result.substr(start + 1);
    return result;
}

void CASWDownloadCtrlDataContainer::skipLine(unsigned &position, unsigned size, const char *text) const
{
    CSwdlLock lock(&containerMutex);
    while (position < size && compareText(text + position, sNewLine, 2) != 0 &&
           compareText(text + position, sLineFeed, 1) != 0)
        position++;
    if (position + 1 < size && compareText(text + position, sNewLine, 2) == 0)
        position += 2;
    else if (position < size && compareText(text + position, sLineFeed, 1) == 0)
        position++;
}

CSwdlString CASWDownloadCtrlDataContainer::timeString() const
{
    CHBTrace trace(&traceTime);
    CSwdlLock lock(&containerMutex);
    CHBString text(sDefaultTime);
    CSwdlClockTime now;
    if (currentTime(&now) != -1) {
        CSwdlCalendarTime *time = localTime(&now);
        if (time)
            text.format(sTimeFormat, time->m_year + 1900, time->m_month + 1, time->m_day, time->m_hour, time->m_minute);
    }
    return CSwdlString(text);
}

CSwdlString CASWDownloadCtrlDataContainer::endTimeString() const
{
    CHBTrace trace(&traceEndTime);
    CSwdlLock lock(&containerMutex);
    CHBString text(sDefaultTime);
    CSwdlClockTime now;
    if (currentTime(&now) != -1) {
        CSwdlCalendarTime *time = localTime(&now);
        if (time)
            text.format(sTimeFormat, time->m_year + 1900, time->m_month + 1, time->m_day, time->m_hour, time->m_minute);
    }
    return CSwdlString(text);
}

int CASWDownloadCtrlDataContainer::isDelayRequired(const CSwdlString &device) const
{
    CHBTrace trace(&traceDelay);
    CSwdlLock lock(&containerMutex);
    CSwdlString section;
    section << CSwdlString(sText2) << device << CSwdlString(sText3);
    CSwdlString value = metaInfo()->value(section, CSwdlString(sDelayDownloadAvailable));
    if (value.length() == 0)
        return 0;
    CSwdlString enabled(sTrue);
    if (enabled.compare(value, 1) == 0)
        return 1;
    return isVersionInRange(value);
}

int CASWDownloadCtrlDataContainer::languageOf(const CSwdlString &name) const
{
    CHBTrace trace(&traceLanguage);
    CSwdlLock lock(&containerMutex);
    if (name == sEnglishuk)
        return 1;
    if (name == sGerman)
        return 2;
    if (name == sFrench)
        return 3;
    if (name == sItalian)
        return 4;
    if (name == sSpanish)
        return 5;
    if (name == sDutch)
        return 6;
    if (name == sEnglishus)
        return 7;
    if (name == sSwiss)
        return 8;
    if (name == sJapanese)
        return 9;
    if (name == sChinese)
        return 10;
    if (name == sFrenchcan)
        return 11;
    return 0;
}

CSwdlString CASWDownloadCtrlDataContainer::region() const
{
    CHBTrace trace(&traceRegion);
    CSwdlLock lock(&containerMutex);
    CSwdlString name;
    int region = mmiControl()->region();
    if (region == 1)
        return CSwdlString(sEurope);
    if (region == 2)
        return CSwdlString(sUSA);
    if (region == 3)
        return CSwdlString(sJapan);
    if (region == 4)
        return CSwdlString(sChina);
    if (region == 7)
        return CSwdlString(sKorea);
    if (region == 8)
        return CSwdlString(sRoW);
    return CSwdlString(sUnknown);
}

int CASWDownloadCtrlDataContainer::isSkipped(const CSwdlString &device, int number) const
{
    CSwdlLock lock(&containerMutex);
    CSwdlString name;
    name << device << CSwdlString(sText4) << number;
    return m_skippedDevices.indexOf(name) != -1;
}
