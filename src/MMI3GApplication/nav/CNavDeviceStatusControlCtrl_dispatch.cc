/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CMostHandleC1Eiii=0x08defd28 _ZN11CMostHandleD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN27CNavDeviceStatusControlCtrl12processEventERK10CMostEvent=0x081bae38 _ZN27CNavDeviceStatusControlCtrl8onUpdateERK14SNCUpdateEvent=0x081bb440 */
#include "CNavDeviceStatusControlCtrl.h"

extern const CHBTraceInfo onCommandTrace __asm__("d_09a75ec4");
extern const CHBTraceInfo processEventTrace __asm__("d_09a75ed0");
extern const char unexpectedSet[] __asm__("s_0940b248");
extern const char unexpectedSetGet[] __asm__("s_0940b290");
extern const char unexpectedReasonFunction[] __asm__("s_0940b2dc");
extern const char unexpectedReason[] __asm__("s_0940b328");
extern const char unexpectedUpdateId[] __asm__("s_0940b398");

void CNavDeviceStatusControlCtrl::registerProperties()
{
    m_fblock->userLanguage().registerClient(this);
    m_fblock->databaseLanguage().registerClient(this);
    m_fblock->daylightSaving().registerClient(this);
    m_fblock->timeZone().registerClient(this);
    m_fblock->dateTime().registerClient(this);
    m_fblock->selfTest().registerClient(this);
    m_fblock->databaseInfo().registerClient(this);
    m_fblock->databaseActivation().registerClient(this);
    m_fblock->diagnosis().registerClient(this);
    m_fblock->databaseUpdate().registerClient(this);
}

void CNavDeviceStatusControlCtrl::startDiagnosis(const CMostHandle &handle)
{
    long long key = handle.key();
    CDiagnosisProperty &property = m_fblock->diagnosis();
    CSNCNavStatusControlProxy *proxy = m_proxy;
    proxy->startDiagnosis(handle, property.beginSession(key));
}

void CNavDeviceStatusControlCtrl::onCommand(const CMostEvent &event)
{
    CHBTrace trace(&onCommandTrace);
    const CMostEventMessage &message = event.m_message;
    CMostHandle handle(message.m_session, message.m_device, message.m_sender);
    if (event.m_message.m_opType == 0) {
        switch (event.m_message.m_functionId) {
        case 0x231:
            setUserInterfaceLanguage(handle);
            break;
        case 0x433:
            setDatabaseLanguage(handle);
            break;
        case 0x235:
            setCharacterSet(handle);
            break;
        case 0x237:
            setMetricSystem(handle);
            break;
        case 0x43f:
            setDateTime();
            break;
        default:
            trace.info(unexpectedSet, event.m_message.m_functionId);
            break;
        }
    }
    int reason = event.m_message.m_opType;
    if (reason == 2) {
        switch (event.m_message.m_functionId) {
        case 0x235:
            setCharacterSet(handle);
            break;
        case 0x237:
            setMetricSystem(handle);
            break;
        default:
            trace.info(unexpectedSetGet, event.m_message.m_functionId);
            break;
        }
    } else {
        switch (event.m_message.m_functionId) {
        case 0xfcd:
            startDiagnosis(handle);
            break;
        case 0x43a:
            getDatabaseInfo(handle);
            break;
        case 0x23d:
            startSelfTest(handle);
            break;
        case 0xf81:
            startDatabaseUpdate(handle);
            break;
        case 0xfcc:
            activateDatabase(handle);
            break;
        default:
            trace.info(unexpectedReasonFunction, reason, event.m_message.m_functionId);
            break;
        }
    }
}

void CNavDeviceStatusControlCtrl::processEvent(const CMostEvent &event)
{
    CHBTrace trace(&processEventTrace);
    switch (event.m_message.m_opType) {
    case 12:
        onConnected();
        break;
    case 13:
        onDisconnected();
        break;
    case 0:
    case 1:
    case 2:
    case 6:
    case 8:
    case 11:
    case 16:
        onCommand(event);
        break;
    default:
        trace.error(unexpectedReason);
        break;
    case 14:
        break;
    }
}

void CNavDeviceStatusControlCtrl::onUpdate(const SNCUpdateEvent &event)
{
    CHBTrace trace(&processEventTrace);
    const SNCUpdate &update = event.m_update;
    switch (event.m_update.m_id) {
    case 0xffffffff:
        trace.warning(unexpectedUpdateId);
        break;
    case 0xc0000000:
        updateSystemState(update);
        break;
    case 0xc0000001:
        updateVersion(update);
        break;
    case 0xc0000002:
        updateDatabaseAvailableLanguages(update);
        break;
    case 0xc0000003:
        updateAvailableLanguages(update);
        break;
    case 0xc0000004:
        updateCharacterSets(update);
        break;
    case 0xc0000005:
        updateMetricSystems(update);
        break;
    case 0xc0000006:
        updateDaylightSaving(update);
        break;
    case 0xc0000007:
        updateTimeZone(update);
        break;
    case 0xc0000008:
        updateDatabaseState(update);
        break;
    case 0xc0000009:
        updateDateTime(update);
        break;
    case 0xc000000a:
        updateDatabaseMedium(update);
        break;
    case 0x80000000:
        handleSelfTest(update);
        break;
    case 0x80000001:
        handleUserInterfaceLanguage(update);
        break;
    case 0x80000002:
        handleDatabaseLanguage(update);
        break;
    case 0x80000003:
        handleMetricSystem(update);
        break;
    case 0x80000004:
        handleCharacterSet(update);
        break;
    case 0x80000005:
        handleDatabaseInfo(update);
        break;
    case 0x80000006:
        handleDiagnosis(update);
        break;
    case 0x80000008:
        handleDatabaseUpdate(update);
        break;
    case 0x80000009:
        handleDatabaseActivation(update);
        break;
    case 0x80000007:
        handleSendMOSTError(update);
        break;
    }
}
