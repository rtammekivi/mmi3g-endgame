/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccessPresCtrlRadioUnit.h"

extern const CHBTraceInfo traceRequestWriteInt __asm__("d_09d04ccc");
extern const CHBTraceInfo traceConnectRemoteAccess __asm__("d_09d04c90");
extern const CHBTraceInfo traceProcessState __asm__("d_09d04c6c");
extern const char sRequestWriteIntKey[] __asm__("s_096e3b14");
extern const char sRemoteAccessSiriusMode[] __asm__("s_096e3b54");
extern const char sSendSet[] __asm__("s_096e3b70");
extern const char sRequestWriteIntInvalidKey[] __asm__("s_096e3b7c");
extern const char sConnectedRu[] __asm__("s_096e3bd0");

class CHBLogDevRemoteAccessNotificationEvent {
public:
    char m_pad0[20];
    int m_state;
};

void CEngineeringAccessPresCtrlRadioUnit::unregisterNotifications()
{
    mHBMOSTServiceBrokerProxyPtr->removeNotification(this);
    if (m_remoteAccess) {
        m_remoteAccess->deviceInfo()->removeListener(this);
        m_remoteAccess->version()->removeListener(this);
        m_remoteAccess->status()->removeListener(this);
        m_remoteAccess->fanSpeed()->removeListener(this);
        m_remoteAccess->fotTemperature()->removeListener(this);
        m_remoteAccess->amplifierTemperature()->removeListener(this);
        m_remoteAccess->fotTemperatureMax()->removeListener(this);
        m_remoteAccess->amplifierTemperatureMax()->removeListener(this);
        m_remoteAccess->vcc()->removeListener(this);
        m_remoteAccess->antennaCurrent1()->removeListener(this);
        m_remoteAccess->antennaCurrent2()->removeListener(this);
        m_remoteAccess->dabAntennaCurrent1()->removeListener(this);
        m_remoteAccess->dabAntennaCurrent2()->removeListener(this);
        m_remoteAccess->daVersion()->removeListener(this);
        m_remoteAccess->atmegaVersion()->removeListener(this);
        m_remoteAccess->inicVersion()->removeListener(this);
        m_remoteAccess->dabVersion()->removeListener(this);
        CEngineeringAccessPresCtrlRadioUnit *self = this;
        CHBLogDevRemoteAccessListener *listener = self;
        m_remoteAccess->removeClient(listener);
    }
}

void CEngineeringAccessPresCtrlRadioUnit::requestWriteInt(const EngKey &key, const int &value)
{
    CHBTrace trace(&traceRequestWriteInt);
    trace.info(sRequestWriteIntKey, key);
    switch (key) {
    case 0x2000f:
        trace.info(sRemoteAccessSiriusMode);
        if (m_remoteAccess && m_connected) {
            trace.info(sSendSet);
            m_remoteAccess->siriusMode()->setMode(value);
            m_remoteAccess->siriusMode()->finish(0);
            m_listener->responseWriteInt(1, key, ENG_OK);
        } else {
            m_listener->responseWriteInt(1, key, 6);
        }
        break;
    default:
        trace.info(sRequestWriteIntInvalidKey);
        m_listener->responseWriteInt(1, key, ENG_INVALID_KEY);
        break;
    }
}

void CEngineeringAccessPresCtrlRadioUnit::connectRemoteAccess()
{
    CHBTrace trace(&traceConnectRemoteAccess);
    trace.info(sConnectedRu);
    if (m_remoteAccess) {
        m_remoteAccess->deviceInfo()->addListener(this);
        m_remoteAccess->version()->addListener(this);
        m_remoteAccess->status()->addListener(this);
        m_remoteAccess->fanSpeed()->addListener(this);
        m_remoteAccess->fotTemperature()->addListener(this);
        m_remoteAccess->amplifierTemperature()->addListener(this);
        m_remoteAccess->fotTemperatureMax()->addListener(this);
        m_remoteAccess->amplifierTemperatureMax()->addListener(this);
        m_remoteAccess->vcc()->addListener(this);
        m_remoteAccess->antennaCurrent1()->addListener(this);
        m_remoteAccess->antennaCurrent2()->addListener(this);
        m_remoteAccess->dabAntennaCurrent1()->addListener(this);
        m_remoteAccess->dabAntennaCurrent2()->addListener(this);
        m_remoteAccess->dabAntennaCurrent2()->addListener(this);
        m_remoteAccess->daVersion()->addListener(this);
        m_remoteAccess->atmegaVersion()->addListener(this);
        m_remoteAccess->inicVersion()->addListener(this);
        m_remoteAccess->dabVersion()->addListener(this);
        m_remoteAccess->siriusMode()->addListener(this);
        m_connected = 1;
    }
}

void CEngineeringAccessPresCtrlRadioUnit::processState(const CHBLogDevRemoteAccessNotificationEvent &event)
{
    CHBTrace trace(&traceProcessState);
    int error;
    switch (event.m_state) {
    case 4:
    case 14:
        error = ENG_TRANSACTION_FAILED;
        break;
    case 8:
    case 9:
    case 10:
        error = 8;
        break;
    case 5:
    case 6:
    case 7:
    case 11:
    case 12:
    case 13:
    default:
        error = 5;
        break;
    }
    processResponse(event, error);
}
