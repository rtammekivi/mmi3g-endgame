/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN11CSwdlStringC1EPKc=0x08609af8 _ZN11CSwdlStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZThn28_N21CASWDLLimitedLifetime7onTimerEi=0x0863a6a4 */
#include "CASWDLLimitedLifetime.h"

extern const CHBTraceInfo traceWriteStringResult __asm__("d_09ce35b0");
extern const CHBTraceInfo traceOnTimer __asm__("d_09ce358c");
extern const CHBTraceInfo traceSetExpectedVersion __asm__("d_09ce3538");
extern const CHBTraceInfo traceCheckMetaInfo __asm__("d_09ce355c");
extern const CHBTraceInfo traceMapVersion __asm__("d_09ce3508");
extern const CHBTraceInfo traceWriteIntResult __asm__("d_09ce35c8");
extern const CHBTraceInfo traceGotInfo __asm__("d_09ce3568");
extern const CHBTraceInfo traceReadStringResult __asm__("d_09ce35d4");
extern const CHBTraceInfo traceReadIntResult __asm__("d_09ce35e0");
extern const unsigned short *characterTypes __asm__("d_09a610f0");
extern const char sCurrentVersionWasWrittenSuccessfully[] __asm__("s_095af428");
extern const char sWritingCurrentVersionFailedWeGiveUp[] __asm__("s_095af454");
extern const char sPersistenceReadTimerExpired[] __asm__("s_095af484");
extern const char sPersistenceWriteIntTimerExpired[] __asm__("s_095af4ac");
extern const char sPersistenceWriteStringTimerExpired[] __asm__("s_095af4d0");
extern const char sSetExpectedVersion[] __asm__("s_095af510");
extern const char sSetExpectedVersionIsAlreadySet[] __asm__("s_095af528");
extern const char sLtdLifetimeBolomode[] __asm__("s_095af564");
extern const char sMetainfoSigned[] __asm__("s_095af57c");
extern const char sMetainfoNotSigned[] __asm__("s_095af58c");
extern const char sMetainfoNoEngineering[] __asm__("s_095af5a0");
extern const char sMetainfoEngineering[] __asm__("s_095af5b8");
extern const char sSetResultSync[] __asm__("s_095af5d0");
extern const char sSetResultAsync[] __asm__("s_095af5e0");
extern const char sMapVersionString[] __asm__("s_095af5f4");
extern const char sIllegalVersion[] __asm__("s_095af608");
extern const char sDecimalFormat[] __asm__("s_095af61c");
extern const char sReturningVersion[] __asm__("s_095af620");
extern const char sEngineeringCountdownWasWrittenSuccessfully[] __asm__("s_095af670");
extern const char sWritingEngineeringCountdownFailedWeGiveUp[] __asm__("s_095af6a0");
extern const char sGotInfoFromPersistenceEx[] __asm__("s_095af6d4");
extern const char sGotInfoFromPersistenceCheckCounter[] __asm__("s_095af70c");
extern const char sLifetimeActive[] __asm__("s_095af734");
extern const char sReadCurrentVersion[] __asm__("s_095af754");
extern const char sReadEngineeringCountdown[] __asm__("s_095af76c");

int scanText(const char *text, const char *format, ...) __asm__("FUN_0804b4d8");

inline int isDigit(int c) { return characterTypes[c] & 0x20; }
inline int isAnswer(int nameSpace, long long key, long long expectedKey)
{
    return nameSpace == CASWDLLimitedLifetime::NameSpace && key == expectedKey;
}
inline int isAnswer(int nameSpace, long long key, long long expectedKey, const int &error)
{
    return nameSpace == CASWDLLimitedLifetime::NameSpace && error == 0 && key == expectedKey;
}

void CASWDLLimitedLifetime::responseWriteString(int nameSpace, long long key, const int &error)
{
    CHBTrace trace(&traceWriteStringResult);
    if (isAnswer(nameSpace, key, VersionKey)) {
        if (error == 0) {
            trace.info(sCurrentVersionWasWrittenSuccessfully);
            request(0x80000004, 0);
            m_writeStringTimer.stop();
            versionWritten(1);
        } else if (!m_writeStringTimer.isRunning()) {
            trace.error(sWritingCurrentVersionFailedWeGiveUp);
            request(0x80000004, 0);
            versionWritten(0);
        }
    }
}

void CASWDLLimitedLifetime::onTimer(int timer)
{
    CHBTrace trace(&traceOnTimer);
    if (m_readTimer.isExpired(timer)) {
        trace.info(sPersistenceReadTimerExpired, m_countdownRead, m_versionRead);
        if (!m_countdownRead)
            requestReadInt(NameSpace, CountdownKey);
        if (!m_versionRead)
            requestReadString(NameSpace, VersionKey);
    } else if (m_writeIntTimer.isExpired(timer)) {
        trace.info(sPersistenceWriteIntTimerExpired);
        write(NameSpace, CountdownKey, m_newCountdown);
    } else if (m_writeStringTimer.isExpired(timer)) {
        trace.info(sPersistenceWriteStringTimerExpired);
        write(NameSpace, VersionKey, m_newVersion);
    }
}

int CASWDLLimitedLifetime::setExpectedVersion(const CHBString &version)
{
    CHBTrace trace(&traceSetExpectedVersion);
    if (version != currentVersion()) {
        if (trace.isEnabled(64))
            trace.debug(sSetExpectedVersion, version.c_str());
        m_newVersion = version;
        m_writeStringTimer.start(250, 10);
        request(0x80000004, 1);
        return 1;
    }
    if (trace.isEnabled(64))
        trace.debug(sSetExpectedVersionIsAlreadySet, version.c_str());
    return 0;
}

void CASWDLLimitedLifetime::checkMetaInfo()
{
    CHBTrace trace(&traceCheckMetaInfo);
    m_resultPending = 0;
    if (CASWDownloadCtrlDataContainer::instance()->isBoloMode()) {
        trace.info(sLtdLifetimeBolomode);
    } else if (isMetaInfoSigned()) {
        trace.info(sMetainfoSigned);
        writeCountdown(Unlimited);
        m_resultPending = 1;
    } else {
        trace.info(sMetainfoNotSigned);
        if (!isMetaInfoEngineering()) {
            trace.info(sMetainfoNoEngineering);
            m_stub->metaInfoChecked(0);
            return;
        }
        trace.info(sMetainfoEngineering);
        if (countdown() == Unlimited) {
            writeCountdown(299);
            m_resultPending = 1;
        }
    }
    if (!m_resultPending) {
        trace.info(sSetResultSync);
        m_stub->metaInfoChecked(1);
    } else {
        trace.info(sSetResultAsync);
    }
}

int CASWDLLimitedLifetime::mapVersionString(const CHBString &version)
{
    CHBTrace trace(&traceMapVersion);
    if (trace.isEnabled(64))
        trace.debug(sMapVersionString, version.c_str());
    if (version.length() != 4 || !isDigit(version.charAt(1)) || !isDigit(version.charAt(2))
        || !isDigit(version.charAt(3))) {
        trace.error(sIllegalVersion, version.c_str());
        return -1;
    }
    CSwdlString text(version.c_str());
    text = text.toUpper();
    unsigned number = 0;
    int count = scanText(text.substr(1).c_str(), sDecimalFormat, &number);
    if (count != 1) {
        trace.error(sIllegalVersion, version.c_str());
        return -1;
    }
    int result = -1;
    char letter = text.at(0);
    if (letter >= 'A' && letter <= 'Z')
        result = (letter - 'A') * 1000 + number;
    else if (letter >= '0' && letter <= '9')
        result = (letter + 26) * 1000 + number;
    trace.info(sReturningVersion, result);
    return result;
}

void CASWDLLimitedLifetime::responseWriteInt(int nameSpace, long long key, const int &error)
{
    CHBTrace trace(&traceWriteIntResult);
    if (isAnswer(nameSpace, key, CountdownKey)) {
        if (error == 0) {
            trace.info(sEngineeringCountdownWasWrittenSuccessfully);
            m_writeIntTimer.stop();
            request(0x80000000, 0);
            m_countdown = m_newCountdown;
            updateEngineering();
            if (m_resultPending) {
                m_resultPending = 0;
                m_stub->metaInfoChecked(1);
            }
        } else if (!m_writeIntTimer.isRunning()) {
            trace.error(sWritingEngineeringCountdownFailedWeGiveUp);
            request(0x80000000, 0);
            if (m_resultPending) {
                m_resultPending = 0;
                m_stub->metaInfoChecked(1);
            }
            updateEngineering();
        }
    }
}

void CASWDLLimitedLifetime::gotInfoFromPersistence()
{
    CHBTrace trace(&traceGotInfo);
    int expected = mapVersionString(m_expectedVersion);
    int current = mapVersionString(currentVersion());
    if (trace.isEnabled(64))
        trace.debug(sGotInfoFromPersistenceEx, expected, m_expectedVersion.c_str(), current,
                    currentVersion().c_str(), countdown());
    int check = 1;
    if (countdown() == 300) {
        writeCountdown(Unlimited);
        check = 0;
    }
    if (expected > current || (expected < current && countdown() == Unlimited)
        || (countdown() > 299 && countdown() != Unlimited)) {
        writeCountdown(299);
        check = 0;
    }
    setExpectedVersion(m_expectedVersion);
    if (check) {
        unsigned count = countdown();
        trace.info(sGotInfoFromPersistenceCheckCounter, count);
        if (count == 1) {
            trace.error(sLifetimeActive);
            trace.error(sLifetimeActive);
            trace.error(sLifetimeActive);
            lifetimeExpired();
        } else if (count != Unlimited) {
            writeCountdown(count - 1);
        }
    }
    updateEngineering();
}

void CASWDLLimitedLifetime::responseReadString(int nameSpace, long long key, const CHBString &value, const int &error)
{
    CHBTrace trace(&traceReadStringResult);
    if (isAnswer(nameSpace, key, VersionKey, error)) {
        if (trace.isEnabled(64))
            trace.debug(sReadCurrentVersion, value.c_str());
        m_versionRead = 1;
        m_currentVersion = value;
        request(0x80000005, 0);
        if (m_countdownRead) {
            m_readTimer.stop();
            gotInfoFromPersistence();
        }
    }
}

void CASWDLLimitedLifetime::responseReadInt(int nameSpace, long long key, int value, const int &error)
{
    CHBTrace trace(&traceReadIntResult);
    if (isAnswer(nameSpace, key, CountdownKey, error)) {
        trace.info(sReadEngineeringCountdown, value);
        m_countdownRead = 1;
        m_countdown = (unsigned short)value;
        request(0x80000001, 0);
        if (m_versionRead) {
            m_readTimer.stop();
            gotInfoFromPersistence();
        }
    }
}
