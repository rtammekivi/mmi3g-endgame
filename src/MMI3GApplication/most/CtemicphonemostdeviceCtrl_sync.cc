/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/most */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN12CMostPayloadC1Ev=0x0807dd08 _ZN12CMostPayloadD1Ev=0x0807d524 _ZN16CtemicMostHandleC1ERK12CMostMessage=0x089ed5cc _ZN16CtemicMostHandleD1Ev=0x089ed728 */
#include "CtemicphonemostdeviceCtrl.h"

extern const char connectRetry[] __asm__("s_097263d4");
extern const char connectUnknown[] __asm__("s_09726430");
extern const char connectNotAvailable[] __asm__("s_09726484");
extern const char disconnectRetry[] __asm__("s_097264e0");
extern const char disconnectUnknown[] __asm__("s_09726540");
extern const char disconnectNotAvailable[] __asm__("s_09726598");

void CtemicphonemostdeviceCtrl::onConnectSync(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneConnectSyncProperty &prop = m_fblock->connectSync;
    CMostPayload payload;
    int opType = 0;
    int request = msg.m_opType;
    CHBTrace trace(&phoneTrace);
    switch (msg.m_opType) {
    case 8:
        if (m_syncState == 0) {
            m_syncState = 3;
            prop.setReceiver(msg.m_sender);
            m_connectReceiver = msg.m_sender;
            m_connection->connect(m_client, CHBString(mostSubSystemName()), prop.sink(), CMostPayload());
        } else {
            opType = 64;
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::onDisconnectSync(Ctemicphoneapi *api, const CMostMessage &msg)
{
    CPhoneDisconnectSyncProperty &prop = m_fblock->disconnectSync;
    CMostPayload payload;
    int request = msg.m_opType;
    CHBTrace trace(&phoneTrace);
    int opType = 0;
    switch (msg.m_opType) {
    case 8:
        if (m_syncState == 0) {
            m_syncState = 4;
            m_disconnectReceiver = msg.m_sender;
            m_connection->disconnect(m_client, CHBString(mostSubSystemName()));
        } else {
            opType = 64;
        }
        break;
    default:
        payload << request;
        opType = 4;
        break;
    }
    if (opType) {
        prop.setOpType(opType);
        prop.setPayload(payload);
        prop.setReceiver(msg.m_sender);
        prop.send();
    } else {
        prop.setPending(0);
    }
}

void CtemicphonemostdeviceCtrl::processConnectSyncInitResource(const int &status, const int &request)
{
    CMostPayload payload;
    CPhoneConnectSyncProperty &prop = m_fblock->connectSync;
    CHBTrace trace(&phoneTrace);
    if (request == 2) {
        switch (status) {
        case 0:
            prop.setPending(0);
            prop.setConnection(prop.connection());
            break;
        case 1:
            trace.warning(connectRetry);
            prop.setOpType(64);
            break;
        default:
            trace.warning(connectUnknown);
            prop.setOpType(32);
            payload << 16;
            prop.setPayload(payload);
            break;
        }
    } else {
        trace.error(connectNotAvailable);
        prop.setOpType(32);
        payload << 16;
        prop.setPayload(payload);
    }
    prop.setReceiver(m_connectReceiver);
    prop.send();
    m_syncState = 0;
}

void CtemicphonemostdeviceCtrl::processDisconnectSyncDeinitResource(const int &status, const int &request)
{
    CMostPayload payload;
    CPhoneDisconnectSyncProperty &prop = m_fblock->disconnectSync;
    CHBTrace trace(&phoneTrace);
    if (request == 2) {
        switch (status) {
        case 0:
            prop.setPending(0);
            prop.setConnection(prop.connection());
            break;
        case 1:
            trace.warning(disconnectRetry);
            prop.setOpType(64);
            prop.setData(0xdead);
            break;
        default:
            trace.warning(disconnectUnknown);
            prop.setOpType(32);
            payload << 16;
            prop.setPayload(payload);
            break;
        }
    } else {
        trace.error(disconnectNotAvailable);
        prop.setOpType(32);
        payload << 16;
        prop.setPayload(payload);
    }
    prop.setReceiver(m_disconnectReceiver);
    prop.send();
    m_syncState = 0;
}
