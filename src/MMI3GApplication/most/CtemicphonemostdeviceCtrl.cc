/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 _ZN14CMostSubSystemC2EPKc=0x089ed9b4 _ZN14CMostSubSystemD2Ev=0x089ed970 _ZN19CtemicphoneListenerC2Ev=0x089dfa08 _ZN13CHBSyncClientC2Ev=0x08de84b8 _ZN13CHBSyncClientD2Ev=0x08de84dc _ZN16CHBTimerListenerC2Ev=0x0808581c _ZN16CHBTimerListenerD2Ev=0x080857fc _ZN8CHBTimerC1EP16CHBTimerListener=0x08094968 _ZN8CHBTimerD1Ev=0x08094ab4 _ZN17CPhoneSyncSourcesC1Ev=0x089e97a8 _ZN14CSyncSourceMapC2Ev=0x081c419c _ZN14CSyncSourceMapC1ERKS_=0x081c4e1c _ZN14CSyncSourceMapD1Ev=0x081c412c _ZN14CSyncSourceMapD2Ev=0x081c412c _ZN16CPhoneSyncSourceC1ERK9CHBStringiS2_iii=0x081c3bcc _ZN16CPhoneSyncSourceD1Ev=0x081c3cc4 _ZN17CSyncClientConfigC2EiPKciRK14CSyncSourceMap=0x081cbcec _ZN22CPhoneSyncClientConfigC1EiPKci14CSyncSourceMap=0x089e984c _ZN22CPhoneSyncClientConfigD1Ev=0x089e975c _ZTV22CPhoneSyncClientConfig=0x097255e8 _ZN11CSyncClientC1ERK22CPhoneSyncClientConfig=0x081cb2ac _ZN11CSyncClientD1Ev=0x081c4840 _ZTV25CtemicphonemostdeviceCtrl=0x09725288 _ZN25CtemicphonemostdeviceCtrlC1EPKciPvS1_=0x089e9b1c _ZN25CtemicphonemostdeviceCtrlD0Ev=0x089e98e8 _ZN25CtemicphonemostdeviceCtrlD1Ev=0x089e9a10 _Znwj=0x0807e738 _ZdlPv=0x0807e414 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char emptyText[] __asm__("d_097256b4");
int startSending(CMostProperty &prop, int interval, int count) __asm__("FUN_08c73800");

extern const char outputName[] __asm__("s_097268f0");
extern const char connectionName[] __asm__("s_097268e0");
extern const char noService[] __asm__("s_097268f8");
const char *phoneSourceName() __asm__("FUN_0897a79c");

CPhoneSyncSources::CPhoneSyncSources()
{
    insert(1, CPhoneSyncSource(phoneSourceName(), 2, phoneSourceName(), 0, 0, 0));
}

CPhoneSyncClientConfig::CPhoneSyncClientConfig(int id, const char *connection, int flags, CSyncSourceMap sources)
    : CSyncClientConfig(id, connection, flags, CSyncSourceMap(sources))
{
}

CtemicphonemostdeviceCtrl::CtemicphonemostdeviceCtrl(const char *name, int id, void *service, const char *version)
    : CMostSubSystem(name), m_service(service), m_connection(CSyncConnection::find(connectionName)), m_output(outputName), m_connectReceiver(0), m_disconnectReceiver(0), m_config((unsigned char)id, connectionName, 0, m_sources.sources()), m_syncClient(m_config), m_fblock(m_syncClient.fblock()), m_1bc(0), m_syncState(0), m_smsDeleteIndex(0), m_smsReadIndex(0), m_callCount(0), m_code(emptyText), m_callTimer(0), m_phoneType(0)
{
    CHBTrace trace(&phoneTrace);
    if (m_service == 0)
        trace.error(noService);
    CMostProperty &property2 = m_fblock->property2;
    CMostProperty &property3 = m_fblock->property3;
    CMostProperty &property4 = m_fblock->property4;
    CMostProperty &property1 = m_fblock->property1;
    CMostProperty &property5 = m_fblock->property5;
    CMostProperty &property6 = m_fblock->property6;
    CPhoneLockStateProperty &lockState = m_fblock->lockState;
    CMostProperty &property7 = m_fblock->property7;
    CPhoneNetworkOperatorsProperty &networkOperators = m_fblock->networkOperators;
    CPhoneCallStateProperty &callState = m_fblock->callState;
    CPhoneSIMCardReaderProperty &simCardReader = m_fblock->simCardReader;
    CPhoneCallDurationProperty &callDuration = m_fblock->callDuration;
    CPhoneCallInfoProperty &callInfo = m_fblock->callInfo;
    CPhoneSignalQualityProperty &signalQuality = m_fblock->signalQuality;
    CPhoneLineStateProperty &lineState = m_fblock->lineState;
    CPhoneRegisterStateProperty &registerState = m_fblock->registerState;
    CPhoneHandsfreeProperty &handsfree = m_fblock->handsfree;
    CPhonePowerStateProperty &powerState = m_fblock->powerState;
    CPhoneAudioPropertiesProperty &audioProperties = m_fblock->audioProperties;
    CPhoneSMSNotificationProperty &smsNotification = m_fblock->smsNotification;
    CPhoneVoiceMailNumberProperty &voiceMailNumber = m_fblock->voiceMailNumber;
    CPhoneCallWaitingStatusProperty &callWaitingStatus = m_fblock->callWaitingStatus;
    CPhoneCLIRStatusProperty &clirStatus = m_fblock->clirStatus;
    CPhoneBatteryChargeProperty &batteryCharge = m_fblock->batteryCharge;
    CPhoneSMSListProperty &smsList = m_fblock->smsList;
    CPhoneCradleStateProperty &cradleState = m_fblock->cradleState;
    CPhoneVersionProperty &versionInfo = m_fblock->version;
    CPhoneSMSStoragesProperty &smsStorages = m_fblock->smsStorages;
    m_fblock->registerClient(this);
    property1.setOpType(3);
    property1.send();
    property2.setOpType(3);
    property2.send();
    property3.setOpType(3);
    property3.send();
    property4.setOpType(3);
    property4.send();
    property5.setOpType(3);
    property5.send();
    property6.setOpType(3);
    property6.send();
    lockState.setState(255);
    lockState.send();
    property7.setOpType(3);
    property7.send();
    unsigned char count;
    unsigned char i;
    count = networkOperators.m_count;
    for (i = 0; i < count; i++) {
        networkOperators.setName(i, CHBString(emptyText));
        networkOperators.setCode(i, CHBString(emptyText));
        networkOperators.setAvailability(i, 0);
        networkOperators.setTechnology(i, 7);
        networkOperators.setCodeCoding(0, 255);
        networkOperators.setNameCoding(0, 255);
    }
    networkOperators.resize(0);
    networkOperators.startSending(12, -1, -1);
    count = callState.m_capacity;
    for (i = 0; i < count; i++) {
        callState.setMode(i, 0);
        callState.setState(i, 0);
    }
    callState.resize(0);
    callState.startSending(12, -1, -1);
    count = simCardReader.m_count;
    for (i = 0; i < count; i++) {
        simCardReader.setInserted(i, 0);
    }
    simCardReader.resize(1);
    simCardReader.startSending(12, -1);
    m_callTimer = new CHBTimer(this);
    count = callDuration.m_count;
    for (i = 0; i < count; i++) {
        callDuration.setDuration(i, 0);
    }
    callDuration.resize(0);
    callDuration.send();
    count = callInfo.m_capacity;
    for (i = 0; i < count; i++) {
        callInfo.setNumber(i, CHBString(emptyText));
        callInfo.setName(i, CHBString(emptyText));
    }
    callInfo.resize(0);
    callInfo.startSending(12, -1, -1);
    signalQuality.setPercent(0);
    signalQuality.send();
    lineState.setState(255);
    lineState.send();
    registerState.setState(255);
    handsfree.send();
    handsfree.setMuted(0);
    handsfree.send();
    powerState.setState(255);
    powerState.send();
    cradleState.setState(255);
    cradleState.send();
    audioProperties.setInbandRinging(0);
    audioProperties.setSignalAvailable(0);
    audioProperties.setEchoCancellation(0);
    audioProperties.send();
    smsNotification.setKind(0);
    smsNotification.send();
    if (version)
        versionInfo.setVersion(CHBString(version));
    else
        versionInfo.setVersion(CHBString(emptyText));
    versionInfo.send();
    voiceMailNumber.setType(2);
    voiceMailNumber.setNumber(CHBString(emptyText));
    voiceMailNumber.send();
    callWaitingStatus.setVoice(0);
    callWaitingStatus.setData(0);
    callWaitingStatus.setFax(0);
    callWaitingStatus.send();
    clirStatus.setMode(2);
    clirStatus.setStatus(0);
    clirStatus.send();
    batteryCharge.setLevel(0);
    batteryCharge.setCharging(0);
    batteryCharge.send();
    smsList.resize(0);
    smsList.send();
    smsStorages.resize(0);
    smsStorages.send();
}

CtemicphonemostdeviceCtrl::~CtemicphonemostdeviceCtrl()
{
    m_fblock->unregisterNotification(this);
    if (m_callTimer) {
        m_callTimer->stop();
        delete m_callTimer;
        m_callTimer = 0;
    }
    m_fblock->unregisterClient(this);
}
