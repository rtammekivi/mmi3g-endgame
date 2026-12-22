/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN24CSNCNavStatusControlImplC1Ev=0x081f2bbc _ZN24CSNCNavStatusControlImplD1Ev=0x081f2ae8 _ZN24CSNCNavStatusControlImplD0Ev=0x081f29e0 _ZTV24CSNCNavStatusControlImpl=0x09415908 _ZN16CNavStatusObjectC2Ev=0x08075388 _ZN16CNavStatusObjectD2Ev=0x080753b4 _ZN24CSNCNavStatusControlStubC2Ev=0x08e4e488 _ZN24CSNCNavStatusControlStubD2Ev=0x08e4e55c _ZN20CNavStatusRingReaderC2Ev=0x08e45ecc _ZN20CNavStatusRingReaderD2Ev=0x08e45ee4 _ZN23CNavStatusTimerListenerC2Ev=0x0808581c _ZN23CNavStatusTimerListenerD2Ev=0x080857fc _ZN15CNavStatusTimerC1EP23CNavStatusTimerListener=0x08094968 _ZN15CNavStatusTimerD1Ev=0x08094ab4 _ZN15CNavOrderVectorC1Ei=0x08e469f4 _ZN15CNavOrderVectorD1Ev=0x08e46964 _ZN20CNavStatusControlDsmC1EP24CSNCNavStatusControlImpl=0x081f3e1c _ZN20CNavStatusControlDsmD1Ev=0x081f3d80 _ZN24CNavStatusControlFromICBC1EP24CSNCNavStatusControlImpl=0x081f33e4 _ZN24CNavStatusControlFromICBD1Ev=0x081f3434 _ZdlPv=0x0807e414 _ZN20CNavCharacterSetListC1Ev=0x08e3f498 _ZN20CNavCharacterSetListD1Ev=0x08e3f468 _ZN20CNavMetricSystemListC1Ev=0x08e38b28 _ZN20CNavMetricSystemListD1Ev=0x08e38b08 _ZN16CNavLanguageCodeC1Ev=0x08e3bfb4 _ZN16CNavLanguageCodeD1Ev=0x08e3c004 _ZN16CNavLanguageListC1Ei=0x08e3b8ac _ZN16CNavLanguageListD1Ev=0x08e3bbe4 _ZN11SNavVersionC1Ev=0x081cbe84 _ZN11SNavVersionD1Ev=0x081cbef0 _ZN14CNavDataBufferC1Ei=0x08defe44 _ZN14CNavDataBufferD1Ev=0x08defea8 _ZN12CNavDateTimeC1Ev=0x08e3e8a4 _ZN12CNavDateTimeD1Ev=0x08e3e908 */
#include "CSNCNavStatusControlImpl.h"

enum {
    MAX_ORDERS = 8,
    MAX_LANGUAGES = 16,
    MAX_ERRORS = 10,
    TIMER_INTERVAL = 1000
};

CSNCNavStatusControlImpl::CSNCNavStatusControlImpl()
    : m_timer(this), m_auftragVector(MAX_ORDERS), m_controlChannel(statusRingSpeicher.openControlChannel()),
      m_outputChannel(statusRingSpeicherICB.openOutputChannel()), m_dsm(this), m_fromICB(this), m_errorCount(0)
{
    setNotification(0);
    m_timer.start(TIMER_INTERVAL, -1);
    setStateOfOperation(0);
    {
        CNavDataBuffer buffer(8);
        buffer.writeCount(1);
        const unsigned char characterSet = 1;
        characterSetResult(characterSet);
        buffer.writeByte(1);
        CNavCharacterSetList characterSets;
        characterSets.read(buffer);
        setAvailableCharacterSets(characterSets);
    }
    {
        CNavDataBuffer buffer(8);
        buffer.writeCount(1);
        const unsigned char metricSystem = 1;
        metricSystemResult(metricSystem);
        buffer.writeByte(1);
        CNavMetricSystemList metricSystems;
        metricSystems.read(buffer);
        setAvailableMetricSystems(metricSystems);
    }
    {
        CNavLanguageCode language;
        const unsigned char result = 255;
        userInterfaceLanguageResult(language, result);
        databaseLanguageResult(language, result);
        CNavLanguageList languages(MAX_LANGUAGES);
        setAvailableUserInterfaceLanguages(languages);
        setAvailableDatabaseLanguages(languages);
    }
    {
        SNavVersion version;
        setVersion(version);
        setDiskStatus(0);
        setDiskKind(0);
    }
}

CSNCNavStatusControlImpl::~CSNCNavStatusControlImpl()
{
    setNotification(1);
    m_timer.stop();
}

void CSNCNavStatusControlImpl::onTimer(const CNavTimerEvent &event)
{
    if (*event.m_timer == m_timer) {
        CNavDateTime dateTime;
        requestDateTime(dateTime);
        if (++m_errorCount > MAX_ERRORS) {
            m_errorCount = 0;
            setStateOfOperation(stateOfOperation());
        }
    }
}
